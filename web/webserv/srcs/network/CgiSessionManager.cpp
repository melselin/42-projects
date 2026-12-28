#include "../../includes/network/CgiSessionManager.hpp"
#include "../../includes/network/HttpProtocolUtils.hpp"

#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <signal.h>
#include <sstream>
#include <stdexcept>
#include <sys/wait.h>
#include <unistd.h>

namespace {
volatile sig_atomic_t g_cgiChildExited = 0;

void cgiSigchldHandler(int) {
    g_cgiChildExited = 1;
}

void setPipeNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) {
        throw std::runtime_error("Fcntl F_GETFL failed: " + std::string(strerror(errno)));
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0) {
        throw std::runtime_error("Fcntl F_SETFL failed: " + std::string(strerror(errno)));
    }
}
}

// ----------------------------------------------------------------------------
// ~CONSTRUCTOR / DESTRUCTOR
// ----------------------------------------------------------------------------

CgiSessionManager::CgiSessionManager(EpollWrapper& epoll, SocketManager& socketManager,
                                     ErrorHandler& errorHandler, CgiHandler& cgiHandler)
    : _epoll(epoll), _socket_manager(socketManager),
      _error_handler(errorHandler), _cgi_handler(cgiHandler) {
}

CgiSessionManager::~CgiSessionManager() {
}

void CgiSessionManager::installSignalHandler() {
    signal(SIGCHLD, cgiSigchldHandler);
}

bool CgiSessionManager::consumeChildExitedFlag() {
    if (g_cgiChildExited) {
        g_cgiChildExited = 0;
        return true;
    }
    return false;
}

// ----------------------------------------------------------------------------
// ~REQUEST CLASSIFICATION
// ----------------------------------------------------------------------------

bool CgiSessionManager::isCgiRequest(const Request& req, const ServerConfig& scfg,
                                     const LocationConfig*& loc) const {
    loc = scfg.matchLocation(req.url);
    if (loc == NULL) {
        return false;
    }
    // Delegates to CgiHandler so classification and CgiPlan-building agree
    // on what counts as a CGI URL - including requests with PATH_INFO
    // (extra path segments after the script name, e.g. /cgi-bin/foo.py/x).
    return _cgi_handler.isCgiUrl(req.url, loc->cgi_ext);
}

bool CgiSessionManager::ownsFd(int fd) const {
    return _cgiFdToClient.find(fd) != _cgiFdToClient.end();
}

bool CgiSessionManager::hasJobFor(int client_fd) const {
    return _cgiJobs.find(client_fd) != _cgiJobs.end();
}

// ----------------------------------------------------------------------------
// ~JOB STARTUP
// ----------------------------------------------------------------------------

std::string CgiSessionManager::start(const Request& req, const ServerConfig& scfg,
                                     const LocationConfig& loc, int client_fd) {
 // Interpreter + script path resolution lives in CgiHandler, it's pure
 // path/string logic with no process state
    CgiPlan plan;
    if (!_cgi_handler.prepare(req, loc, plan)) {
        return _error_handler.make(500).responseBuilder();
    }

    // Create pipes
    int stdinPipe[2];
    int stdoutPipe[2];
    if (pipe(stdinPipe) < 0 || pipe(stdoutPipe) < 0) {
        return _error_handler.make(500).responseBuilder();
    }

// Only make the parent side of the pipes non blocking because it is managed by epoll. 
    try {
        setPipeNonBlocking(stdinPipe[1]);
        setPipeNonBlocking(stdoutPipe[0]);
    } catch (...) {
        close(stdinPipe[0]);
        close(stdinPipe[1]);
        close(stdoutPipe[0]);
        close(stdoutPipe[1]);
        return _error_handler.make(500).responseBuilder();
    }

    // Fork
    pid_t pid = fork();
    if (pid < 0) {
        close(stdinPipe[0]);
        close(stdinPipe[1]);
        close(stdoutPipe[0]);
        close(stdoutPipe[1]);
        return _error_handler.make(500).responseBuilder();
    }

    // CHILD PROCESS
    if (pid == 0) {
        // Redirect file descriptors
        dup2(stdinPipe[0], STDIN_FILENO);
        dup2(stdoutPipe[1], STDOUT_FILENO);
        dup2(stdoutPipe[1], STDERR_FILENO);

        close(stdinPipe[0]);
        close(stdinPipe[1]);
        close(stdoutPipe[0]);
        close(stdoutPipe[1]);

        if (chdir(plan.scriptDir.c_str()) != 0) {
            _exit(1);
        }

        // Absolute SCRIPT_FILENAME (for PHP CGI)
        char cwd[4096];
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            _exit(1);
        }
        std::string absoluteScript = std::string(cwd) + "/" + plan.scriptFile;

        std::vector<std::string> env = _cgi_handler.buildEnv(req, scfg, plan, absoluteScript);
        std::vector<std::string> argvStrings = _cgi_handler.buildArgv(plan);

        // Build environment pointer array
        std::vector<char*> envp;
        for (size_t i = 0; i < env.size(); i++) {
            envp.push_back(const_cast<char*>(env[i].c_str()));
        }
        envp.push_back(NULL);

        // Build argv (interpreter + script)
        std::vector<char*> argv;
        for (size_t i = 0; i < argvStrings.size(); i++) {
            argv.push_back(const_cast<char*>(argvStrings[i].c_str()));
        }
        argv.push_back(NULL);

        // Execute CGI script
        execve(plan.interpreterPath.c_str(), &argv[0], &envp[0]);
        _exit(1);
    }

    // PARENT PROCESS
    close(stdinPipe[0]);
    close(stdoutPipe[1]);

    // Create CGI job
    CgiJob job;
    job.request = req;
    job.serverConfig = scfg;
    job.locationConfig = loc;
    job.interpreterPath = plan.interpreterPath;
    job.scriptPath = plan.scriptPath;
    job.stdinBuffer = req.body;
    job.stdinOffset = 0;
    job.stdinFd = stdinPipe[1];
    job.stdoutFd = stdoutPipe[0];
    job.pid = pid;
    job.reaped = false;
    job.startTime = time(NULL);

    // Save job
    _cgiJobs[client_fd] = job;
    _cgiFdToClient[job.stdoutFd] = client_fd;

    // Add stdin to epoll
    if (job.stdinBuffer.empty()) {
        close(job.stdinFd);
        _cgiJobs[client_fd].stdinFd = -1;
    } else {
        _cgiFdToClient[job.stdinFd] = client_fd;
        _epoll.addFd(job.stdinFd, EPOLLOUT);
    }

    // Add stdout to epoll
    _epoll.addFd(job.stdoutFd, EPOLLIN);

    return "";
}

// ----------------------------------------------------------------------------
// ~PIPE EVENT HANDLING
// ----------------------------------------------------------------------------

int CgiSessionManager::handlePipeEvent(int fd, uint32_t events) {
    std::map<int, int>::iterator clientIt = _cgiFdToClient.find(fd);
    if (clientIt == _cgiFdToClient.end()) {
        return -1;
    }
    int client_fd = clientIt->second;
    std::map<int, CgiJob>::iterator jobIt = _cgiJobs.find(client_fd);
    if (jobIt == _cgiJobs.end()) {
        _cgiFdToClient.erase(clientIt);
        return -1;
    }

    CgiJob& job = jobIt->second;

    // STDIN write single write() call per EPOLLOUT event, no errno branching.
    // epoll already told us this fd is writable, so we trust that and issue
    // exactly one write(); if more data remains, epoll (level-triggered) will
    // report EPOLLOUT again on the next wait() and we'll continue then.
    if (fd == job.stdinFd && (events & EPOLLOUT)) {
        ssize_t written = ::write(job.stdinFd,
                                  job.stdinBuffer.c_str() + job.stdinOffset,
                                  job.stdinBuffer.size() - job.stdinOffset);
        if (written < 0) {
            // epoll reported writable, so a negative return here is a genuine
            // error, not a would-block condition to retry on. Copy out what
            // we need before cleanupJob() erases `job` from the map.
            ServerConfig failedScfg = job.serverConfig;
            cleanupJob(client_fd);
            _socket_manager.appendResponseBuffer(client_fd,
                _error_handler.makeForServer(500, "", failedScfg).responseBuilder());
            _epoll.modifyFd(client_fd, EPOLLIN | EPOLLOUT);
            return client_fd;
        }
        if (written > 0) {
            job.stdinOffset += static_cast<size_t>(written);
        }
        if (job.stdinOffset >= job.stdinBuffer.size()) {
            _epoll.removeFd(job.stdinFd);
            ::close(job.stdinFd);
            _cgiFdToClient.erase(job.stdinFd);
            job.stdinFd = -1;
        }
    }

    // STDOUT read single read() call per event, no errno branching.
    // Handles HUP/ERR too: if EPOLLIN is set we read once; the pipe is only
    // considered closed once that read hits real EOF (or there was no data
    // to read at all this round), see the close condition below for why.
    if (fd == job.stdoutFd && (events & (EPOLLIN | EPOLLHUP | EPOLLERR))) {
        bool reachedEOF = false;
        bool gotData = false;

        if (events & EPOLLIN) {
            char buffer[BUFFER_SIZE];
            ssize_t readBytes = ::read(job.stdoutFd, buffer, sizeof(buffer));
            if (readBytes < 0) {
                // epoll reported readable, so a negative return here is a
                // genuine error, not a would-block condition to retry on.
                // Copy out what we need before cleanupJob() erases `job`.
                ServerConfig failedScfg = job.serverConfig;
                cleanupJob(client_fd);
                _socket_manager.appendResponseBuffer(client_fd,
                    _error_handler.makeForServer(500, "", failedScfg).responseBuilder());
                _epoll.modifyFd(client_fd, EPOLLIN | EPOLLOUT);
                return client_fd;
            } else if (readBytes == 0) {
                reachedEOF = true;
            } else {
                job.stdoutBuffer.append(buffer, static_cast<size_t>(readBytes));
                gotData = true;
            }
        }

        if (reachedEOF || (!gotData && (events & (EPOLLHUP | EPOLLERR)))) {
            _epoll.removeFd(job.stdoutFd);
            ::close(job.stdoutFd);
            _cgiFdToClient.erase(job.stdoutFd);
            job.stdoutFd = -1;
        }
    }

    // A job is ready to finalize once BOTH of these are true:
    //   (a) stdout has been fully drained and closed (job.stdoutFd == -1)
    //   (b) the child has been reaped (job.reaped == true)

    if (job.stdoutFd == -1) {
        if (!job.reaped) {
            int status = 0;
            pid_t reap = waitpid(job.pid, &status, WNOHANG);
            if (reap == job.pid) {
                job.reaped = true;
                job.failed = (WIFSIGNALED(status) != 0) ||
                             (WIFEXITED(status) && WEXITSTATUS(status) != 0);
            } else if (reap < 0 && errno == ECHILD) {
                // Child already reaped elsewhere (for example reapChildren() lost
                // this race the other way, or a prior call here already
                // reaped it) exit status isn't available to us anymore,
                // so fall back to trusting whatever output was captured.
                job.reaped = true;
            }
        }

        if (job.reaped) {
            Response res = _buildCgiResponse(job);
            _socket_manager.appendResponseBuffer(client_fd, res.responseBuilder(job.request.method == "HEAD"));
            cleanupJob(client_fd);
            _epoll.modifyFd(client_fd, EPOLLIN | EPOLLOUT);
            return client_fd;
        }
        // stdout is closed but the child hasn't been reaped yet (still
        // running, or the reap simply hasn't happened yet) leave the job
        // in place. reapChildren() will pick it up and finalize it as soon
        // as waitpid() succeeds, since job.stdoutFd == -1 already holds.
    }
    return -1;
}

// ----------------------------------------------------------------------------
// ~REAPING AND TIMEOUTS
// ----------------------------------------------------------------------------

std::vector<int> CgiSessionManager::reapChildren() {
    std::vector<int> finishedClients;
    for (std::map<int, CgiJob>::iterator it = _cgiJobs.begin(); it != _cgiJobs.end(); ++it) {
        CgiJob& job = it->second;

        // Skip if already reaped
        if (job.reaped) {
            continue;
        }

        int status = 0;
        pid_t reap = waitpid(job.pid, &status, WNOHANG);
        if (reap == job.pid) {
            job.reaped = true;
            job.failed = (WIFSIGNALED(status) != 0) ||
                         (WIFEXITED(status) && WEXITSTATUS(status) != 0);
            if (job.stdoutFd == -1) {
                finishedClients.push_back(it->first);
            }
        } else if (reap < 0 && errno == ECHILD) {
            // Already reaped by someone else; exit status unavailable to
            // us here, so leave job.failed at its default (fall back to
            // trusting the captured output, as before).
            job.reaped = true;
            if (job.stdoutFd == -1) {
                finishedClients.push_back(it->first);
            }
        }
    }

    for (size_t i = 0; i < finishedClients.size(); ++i) {
        int client_fd = finishedClients[i];
        std::map<int, CgiJob>::iterator it = _cgiJobs.find(client_fd);
        if (it == _cgiJobs.end()) {
            continue;
        }
        Response res = _buildCgiResponse(it->second);
        _socket_manager.appendResponseBuffer(client_fd, res.responseBuilder(it->second.request.method == "HEAD"));
        cleanupJob(client_fd);
        _epoll.modifyFd(client_fd, EPOLLIN | EPOLLOUT);
    }
    return finishedClients;
}

std::vector<int> CgiSessionManager::checkTimeouts() {
    time_t now = time(NULL);
    std::vector<int> timedOutClients;

    for (std::map<int, CgiJob>::iterator it = _cgiJobs.begin(); it != _cgiJobs.end(); ++it) {
        if (now - it->second.startTime > 5) {  // 5 second timeout
            timedOutClients.push_back(it->first);
        }
    }

    for (size_t i = 0; i < timedOutClients.size(); ++i) {
        int client_fd = timedOutClients[i];
        std::map<int, CgiJob>::iterator it = _cgiJobs.find(client_fd);
        if (it == _cgiJobs.end()) {
            continue;
        }

        // Kill the CGI process.

        if (it->second.pid > 0) {
            ::kill(it->second.pid, SIGKILL);
            pid_t reaped = waitpid(it->second.pid, NULL, 0);
            it->second.reaped = (reaped == it->second.pid);
            // On the rare failure path (e.g. ECHILD because something else
            // already reaped it), leave reaped as-is: cleanupJob() below
            // will retry the same kill+wait, and if the pid is truly gone
            // there is nothing left to leak.
        }

        // Send 504 Gateway Timeout
        Response res = _error_handler.makeForServer(504, "Gateway Timeout", it->second.serverConfig);
        _socket_manager.appendResponseBuffer(client_fd, res.responseBuilder());
        cleanupJob(client_fd);
        _epoll.modifyFd(client_fd, EPOLLIN | EPOLLOUT);
    }
    return timedOutClients;
}

// ----------------------------------------------------------------------------
// ~CLEANUP
// ----------------------------------------------------------------------------

void CgiSessionManager::cleanupJob(int client_fd) {
    std::map<int, CgiJob>::iterator it = _cgiJobs.find(client_fd);
    if (it == _cgiJobs.end()) {
        return;
    }

    if (it->second.stdinFd != -1) {
        _epoll.removeFd(it->second.stdinFd);
        ::close(it->second.stdinFd);
        _cgiFdToClient.erase(it->second.stdinFd);
    }
    if (it->second.stdoutFd != -1) {
        _epoll.removeFd(it->second.stdoutFd);
        ::close(it->second.stdoutFd);
        _cgiFdToClient.erase(it->second.stdoutFd);
    }
    if (it->second.pid > 0 && !it->second.reaped) {
        // See the matching comment in checkTimeouts(): a blocking wait
        // right after SIGKILL is what actually guarantees the pid is
        // reaped before the job (the only record of this pid) is erased
        // just below. Using WNOHANG here could silently leak a zombie.
        ::kill(it->second.pid, SIGKILL);
        waitpid(it->second.pid, NULL, 0);
        it->second.reaped = true;
    }
    _cgiJobs.erase(it);
}

void CgiSessionManager::cleanupAll() {
    std::vector<int> clientFds;
    for (std::map<int, CgiJob>::const_iterator it = _cgiJobs.begin(); it != _cgiJobs.end(); ++it) {
        clientFds.push_back(it->first);
    }
    for (size_t i = 0; i < clientFds.size(); ++i) {
        cleanupJob(clientFds[i]);
    }
}

// ----------------------------------------------------------------------------
// ~RESPONSE BUILDING
// ----------------------------------------------------------------------------

Response CgiSessionManager::_buildCgiResponse(const CgiJob& job) const {

    if (job.failed) {
        return _error_handler.makeForServer(502, "Bad Gateway", job.serverConfig);
    }

    Response res;
    res.httpVersion = "HTTP/1.1";

    std::string output = job.stdoutBuffer;
    std::string body;

    // Find header-body separation in the CGI output
    size_t headerEnd = output.find("\r\n\r\n");
    size_t separatorLength = 4;

    if (headerEnd == std::string::npos) {
        headerEnd = output.find("\n\n");
        separatorLength = 2;
    }

    // Whole output is body if there is no header
    if (headerEnd == std::string::npos) {
        body = output;
    } else {
        std::string headers = output.substr(0, headerEnd);
        body = output.substr(headerEnd + separatorLength);

        // Parse headers line by line
        size_t start = 0;
        while (start < headers.size()) {
            size_t end = headers.find("\n", start);
            if (end == std::string::npos) {
                end = headers.size();
            }

            std::string line = headers.substr(start, end - start);

            // Strip trailing '\r'
            if (!line.empty() && line[line.size() - 1] == '\r') {
                line.erase(line.size() - 1);
            }

            // Split header into key-value
            size_t colon = line.find(':');
            if (colon != std::string::npos) {
                std::string key = HttpProtocolUtils::trimValue(line.substr(0, colon));
                std::string value = HttpProtocolUtils::trimValue(line.substr(colon + 1));
                std::string lowerKey = HttpProtocolUtils::toLowerCopy(key);

                // Special case: Status header
                if (lowerKey == "status") {
                    std::istringstream iss(value);
                    iss >> res.statusCode;
                    std::getline(iss, res.reasonPhrase);
                    res.reasonPhrase = HttpProtocolUtils::trimValue(res.reasonPhrase);

                    if (res.reasonPhrase.empty()) {
                        res.reasonPhrase = "OK";
                    }
                } else {
                    // Case-insensitive duplicate control
                    bool exists = false;
                    for (std::map<std::string, std::string>::iterator it = res.headerMap.begin();
                         it != res.headerMap.end(); ++it) {
                        if (HttpProtocolUtils::toLowerCopy(it->first) == lowerKey) {
                            exists = true;
                            break;
                        }
                    }

                    if (!exists) {
                        res.headerMap[key] = value;
                    }
                }
            }

            start = end + 1;
        }
    }

    // Default status code and reason phrase
    if (res.statusCode == 0) {
        res.statusCode = 200;
    }
    if (res.reasonPhrase.empty()) {
        res.reasonPhrase = "OK";
    }

    // Content-Type check (case-insensitive)
    bool hasContentType = false;
    for (std::map<std::string, std::string>::iterator it = res.headerMap.begin();
         it != res.headerMap.end(); ++it) {
        if (HttpProtocolUtils::toLowerCopy(it->first) == "content-type") {
            hasContentType = true;
            break;
        }
    }

    if (!hasContentType) {
        res.headerMap["Content-Type"] = "text/plain";
    }

    res.body = body;
    return res;
}
