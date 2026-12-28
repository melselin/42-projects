#include "../../includes/network/ClientConnectionHandler.hpp"
#include "../../includes/network/HttpProtocolUtils.hpp"
#include "../../includes/http/request.hpp"
#include "../../includes/routing/Router.hpp"

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <stdexcept>
#include <sys/socket.h>

// ----------------------------------------------------------------------------
// ~CONSTRUCTOR / DESTRUCTOR
// ----------------------------------------------------------------------------

ClientConnectionHandler::ClientConnectionHandler(EpollWrapper& epoll, SocketManager& socketManager,
                                                  ErrorHandler& errorHandler,
                                                  CgiSessionManager& cgiSessionManager,
                                                  const std::vector<ServerConfig>& servers)
    : _epoll(epoll), _socket_manager(socketManager), _error_handler(errorHandler),
      _cgi_session_manager(cgiSessionManager), _servers(servers) {
}

ClientConnectionHandler::~ClientConnectionHandler() {
}

// ----------------------------------------------------------------------------
// ~REQUEST HANDLING
// ----------------------------------------------------------------------------

// Processes an HTTP request and generates a response
// Returns: The complete HTTP response as a string
std::string ClientConnectionHandler::_handleHttpRequest(const std::string& request, int client_fd) {
    try {
        Request req;
        std::string requestCopy = request;
        req.readRequest(requestCopy, client_fd);
        HttpProtocolUtils::normalizeHeaderMap(req.headerMap);

        // HEAD is "GET without a body" (RFC 7231 4.3.2): every response
        // built below keeps its real Content-Length but omits the body
        // bytes on the wire when the request method is HEAD.
        const bool isHead = (req.method == "HEAD");

        const std::string* contentLength = HttpProtocolUtils::findHeaderValue(req.headerMap, "Content-Length");
        if (contentLength != NULL && HttpProtocolUtils::parseContentLength(*contentLength) == static_cast<size_t>(-1)) {
            Response res = _error_handler.make(400, "Bad Request");
            res.headerMap["Connection"] = "close";
            _socket_manager.setCloseAfterWrite(client_fd, true);
            return res.responseBuilder(isHead);
        }

        // Keep chunked body handling in network layer (independent from Request internals)
        const std::string* transferEncoding = HttpProtocolUtils::findHeaderValue(req.headerMap, "Transfer-Encoding");
        if (transferEncoding != NULL) {
            std::string te = HttpProtocolUtils::toLowerCopy(HttpProtocolUtils::trimValue(*transferEncoding));
            if (te.find("chunked") != std::string::npos) {
                req.body = HttpProtocolUtils::decodeChunkedBody(req.body);
            }
        }

        if (req.errorResponse.statusCode >= 400) //if there's an invalid request
        {
            req.errorResponse.headerMap["Connection"] = "close";
            _socket_manager.setCloseAfterWrite(client_fd, true);
            return req.errorResponse.responseBuilder(isHead);
        }

        if (_servers.empty()) {
            Response res = _error_handler.make(500, "Internal Server Error");
            res.headerMap["Connection"] = "close";
            _socket_manager.setCloseAfterWrite(client_fd, true);
            return res.responseBuilder(isHead);
        }

        // ---- Bonus: cookies & session management -----------------------
        std::map<std::string, std::string> cookies;
        const std::string* cookieHeader = HttpProtocolUtils::findHeaderValue(req.headerMap, "Cookie");
        if (cookieHeader != NULL) {
            cookies = SessionManager::parseCookieHeader(*cookieHeader);
        }
        bool isNewSession = false;
        std::string sessionId = _session_manager.getOrCreateSession(cookies, isNewSession);

        if (_isSessionDemoRequest(req.url)) {
            Response res = _handleSessionDemo(req, sessionId, isNewSession);
            _applyConnectionHeader(res, req, client_fd);
            return res.responseBuilder(isHead);
        }

        const ServerConfig& scfg = _matchServerConfig(client_fd, req);
        const LocationConfig* loc = scfg.matchLocation(req.url);
        if (loc == NULL) {
            Response res = _error_handler.make(404);
            _applyConnectionHeader(res, req, client_fd);
            return res.responseBuilder(isHead);
        }
        if (loc->redirect_code != 0) {
            Response res;
            res.statusCode = loc->redirect_code;
            res.reasonPhrase = _error_handler.reasonPhrase(loc->redirect_code);
            res.headerMap["Location"] = loc->redirect_uri;

            _applyConnectionHeader(res, req, client_fd);
            return res.responseBuilder(isHead);
        }
        if (!loc->methodAllowed(req.method)) {
            Response res = _error_handler.make(405);
            _applyConnectionHeader(res, req, client_fd);
            return res.responseBuilder(isHead);
        }
        size_t limit = (loc->client_max_body_size != 0)
                       ? loc->client_max_body_size
                       : scfg.client_max_body_size;
        if (limit != 0 && req.body.size() > limit) {
            Response res = _error_handler.make(413);
            _applyConnectionHeader(res, req, client_fd);
            return res.responseBuilder(isHead);
        }
        if (_cgi_session_manager.isCgiRequest(req, scfg, loc)) {
            return _cgi_session_manager.start(req, scfg, *loc, client_fd);
        }
        Router router(scfg, _error_handler);
        Response res = router.handle(req);

        if (isNewSession) {
            res.headerMap["Set-Cookie"] = _session_manager.buildSetCookieHeader(sessionId);
        }
        _applyConnectionHeader(res, req, client_fd);
        return res.responseBuilder(isHead);
    } catch (const std::exception&) {
        Response res = _error_handler.make(400, "Bad Request");
        res.headerMap["Connection"] = "close";
        _socket_manager.setCloseAfterWrite(client_fd, true);
        return res.responseBuilder();
    } catch (...) {
        Response res = _error_handler.make(500, "Internal Server Error");
        res.headerMap["Connection"] = "close";
        _socket_manager.setCloseAfterWrite(client_fd, true);
        return res.responseBuilder();
    }
}

// Matches the incoming request to the appropriate server configuration
// req for the parsed HTTP request
// Returns: Reference to the matching ServerConfig
// Throws: std::runtime_error if no server configuration is loaded
const ServerConfig& ClientConnectionHandler::_matchServerConfig(int client_fd, const Request& req) const {
    if (_servers.empty()) {
        throw std::runtime_error("No server configuration loaded");
    }

    struct sockaddr_in localAddr;
    socklen_t len = sizeof(localAddr);
    std::memset(&localAddr, 0, sizeof(localAddr));
    if (getsockname(client_fd, reinterpret_cast<struct sockaddr*>(&localAddr), &len) < 0) {
        return _servers[0];
    }

    const int localPort = ntohs(localAddr.sin_port);
    std::string hostHeader;
    const std::string* hostValue = HttpProtocolUtils::findHeaderValue(req.headerMap, "Host");
    if (hostValue != NULL) {
        hostHeader = HttpProtocolUtils::trimValue(*hostValue);
    }

    const ServerConfig* firstMatch = NULL;
    const ServerConfig* hostMatch = NULL;

    for (size_t i = 0; i < _servers.size(); ++i) {
        if (_servers[i].port != localPort) {
            continue;
        }
        if (firstMatch == NULL) {
            firstMatch = &_servers[i];
        }

        if (!hostHeader.empty()) {
            std::string hostName = HttpProtocolUtils::extractHostName(hostHeader);
            if (!_servers[i].server_name.empty() && _servers[i].server_name == hostName) {
                hostMatch = &_servers[i];
                break;
            }
            if (!_servers[i].server_name.empty() && _servers[i].server_name == hostHeader) {
                hostMatch = &_servers[i];
                break;
            }
        }
    }

    if (hostMatch != NULL) {
        return (*hostMatch);
    }
    if (firstMatch != NULL) {
        return (*firstMatch);
    }
    return (_servers[0]);
}

/*

* HTTP/1.1 keeps connections alive by default unless "Connection: close"
* is sent. HTTP/1.0 closes by default and only keeps the connection alive
* when "Connection: keep-alive" is explicitly requested.
* The response HTTP version matches the request version, and this logic
* is shared by all response paths for consistent behaviour.
  */

void ClientConnectionHandler::_applyConnectionHeader(Response& res, const Request& req, int client_fd) {
    const bool isHttp10 = (req.httpVersion == "HTTP/1.0");

    res.httpVersion = isHttp10 ? "HTTP/1.0" : "HTTP/1.1";

    bool closeAfter = isHttp10; // HTTP/1.0 default: close. HTTP/1.1 default: keep-alive.
    const std::string* connHeader = HttpProtocolUtils::findHeaderValue(req.headerMap, "Connection");
    if (connHeader != NULL) {
        std::string v = HttpProtocolUtils::toLowerCopy(HttpProtocolUtils::trimValue(*connHeader));
        if (v == "close")
            closeAfter = true;
        else if (v == "keep-alive")
            closeAfter = false;
    }
    res.headerMap["Connection"] = closeAfter ? "close" : "keep-alive";
    _socket_manager.setCloseAfterWrite(client_fd, closeAfter);
}

// ----------------------------------------------------------------------------
// ~BONUS: COOKIES & SESSION MANAGEMENT DEMO
// ----------------------------------------------------------------------------

// True for any request under /session-demo. Handled directly here (no
// location config or CGI involved) so the demo works out of the box with
// any configuration file.
bool ClientConnectionHandler::_isSessionDemoRequest(const std::string& url) const {
    static const std::string prefix = "/session-demo";
    return (url.compare(0, prefix.size(), prefix) == 0);
}


Response ClientConnectionHandler::_handleSessionDemo(const Request& req, const std::string& sessionId,
                                                      bool isNewSession) {
    Response res;
    res.statusCode = 200;
    res.reasonPhrase = "OK";
    res.headerMap["Content-Type"] = "text/html; charset=utf-8";

    // Split "/session-demo?a=1&b=2" into path + query
    std::string query;
    size_t qPos = req.url.find('?');
    if (qPos != std::string::npos) {
        query = req.url.substr(qPos + 1);
    }

    // Very small query-string parser: "a=1&b=2" -> map
    std::map<std::string, std::string> params;
    size_t start = 0;
    while (start < query.size()) {
        size_t amp = query.find('&', start);
        if (amp == std::string::npos)
            amp = query.size();
        std::string pair = query.substr(start, amp - start);
        size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            std::string key = SessionManager::urlDecode(pair.substr(0, eq));
            std::string value = SessionManager::urlDecode(pair.substr(eq + 1));
            params[key] = value;
        }
        start = amp + 1;
    }

    if (params.find("reset") != params.end()) {
        _session_manager.destroySession(sessionId);
        res.headerMap["Set-Cookie"] = SessionManager::buildExpireCookieHeader();
        res.body =
            "<!DOCTYPE html><html><head><title>Session reset</title></head>"
            "<body><h1>Session cleared</h1>"
            "<p>Your session has been destroyed and the cookie expired.</p>"
            "<p><a href=\"/session-demo\">Start a new session</a></p>"
            "</body></html>";
        return (res);
    }

    std::map<std::string, std::string>& sessionData = _session_manager.data(sessionId);

    std::map<std::string, std::string>::iterator nameParam = params.find("name");
    if (nameParam != params.end() && !nameParam->second.empty()) {
        sessionData["name"] = nameParam->second;
    }

    int visits = 1;
    std::map<std::string, std::string>::iterator visitsIt = sessionData.find("visits");
    if (visitsIt != sessionData.end()) {
        visits = std::atoi(visitsIt->second.c_str()) + 1;
    }
    std::ostringstream visitsStr;
    visitsStr << visits;
    sessionData["visits"] = visitsStr.str();
    _session_manager.touch(sessionId);

    if (isNewSession) {
        res.headerMap["Set-Cookie"] = _session_manager.buildSetCookieHeader(sessionId);
    }

    std::string greeting = "Hello, stranger!";
    std::map<std::string, std::string>::iterator nameIt = sessionData.find("name");
    if (nameIt != sessionData.end()) {
        greeting = "Hello, " + nameIt->second + "!";
    }

    std::ostringstream body;
    body << "<!DOCTYPE html><html><head><title>Session demo</title></head><body>"
         << "<h1>" << greeting << "</h1>"
         << "<p>Session id: <code>" << sessionId << "</code>"
         << " (<span id=\"session-origin\">" << (isNewSession ? "just created" : "from cookie") << "</span>)</p>"
         << "<p>You have visited this page <span id=\"visit-count\">" << visits
         << "</span> time(s) with this session.</p>"
         << "<form method=\"GET\" action=\"/session-demo\">"
         << "<label>Set your name: <input type=\"text\" name=\"name\"></label>"
         << " <button type=\"submit\">Save</button></form>"
         << "<p><a href=\"/session-demo\">Reload</a> | "
         << "<a href=\"/session-demo?reset=1\">Reset session (logout)</a></p>"
         << "</body></html>";
    res.body = body.str();
    return (res);
}

// ----------------------------------------------------------------------------
// ~CLIENT EVENT HANDLERS
// ----------------------------------------------------------------------------

// Handles incoming data from a client (called when EPOLLIN event occurs)
//
// This function reads available data from the client socket, appends it to the
// client's buffer, and checks if a complete HTTP request has been received.
// It supports pipelining: multiple complete requests in one buffer are all processed.
void ClientConnectionHandler::handleClientData(int client_fd) {
    char buffer[BUFFER_SIZE];

    // Clear the buffer before reading to avoid leftover data
    std::memset(buffer, 0, BUFFER_SIZE);
    ssize_t bytes = _socket_manager.readFromClient(client_fd, buffer, BUFFER_SIZE - 1);

    // Case 1: Read error occurred (network issue, socket problem, etc.)
    if (bytes < 0) {
        std::cerr << "Read error on fd " << client_fd << std::endl;
        _epoll.removeFd(client_fd);
        _cgi_session_manager.cleanupJob(client_fd);
        _socket_manager.closeConnection(client_fd);
        return;
    }

    // Case 2: Client closed the connection (EOF received)
    if (bytes == 0) {
        std::cout << "Client on fd " << client_fd << " disconnected" << std::endl;
        _epoll.removeFd(client_fd);
        _cgi_session_manager.cleanupJob(client_fd);
        _socket_manager.closeConnection(client_fd);
        return;
    }

    // Case 3: Data received successfully - append to client's buffer
    _socket_manager.appendToClientBuffer(client_fd, std::string(buffer, bytes));


// Handle "Expect: 100-continue" after receiving the headers, before the
// body arrives. Otherwise, a client waiting for "100 Continue" and the
// server waiting for the body can block each other.
// This also ensures consistent behaviour across different HTTP clients.

    std::map<int, std::string>& clientBuffersForContinue = _socket_manager.getClientBuffers();
    std::map<int, std::string>::iterator continueIt = clientBuffersForContinue.find(client_fd);
    if (continueIt != clientBuffersForContinue.end() && !_socket_manager.hasSentContinue(client_fd)) {
        size_t headerEnd = continueIt->second.find("\r\n\r\n");
        if (headerEnd != std::string::npos &&
            HttpProtocolUtils::hasExpectContinue(continueIt->second.substr(0, headerEnd))) {
            _socket_manager.appendResponseBuffer(client_fd, "HTTP/1.1 100 Continue\r\n\r\n");
            _socket_manager.markContinueSent(client_fd);

	// "100 Continue" is an interim response, so the connection must stay open
	// to receive the request body and send the final response.
	// Otherwise, the server may close the connection immediately after sending
	// "100 Continue", before the client can send its body.

            _socket_manager.setCloseAfterWrite(client_fd, false);
            _epoll.modifyFd(client_fd, EPOLLIN | EPOLLOUT);
        }
    }

    // Process all complete requests currently in the buffer (pipelining
    // support) - stopping early if one of them starts an async CGI job.
    _drainClientBuffer(client_fd);
}

/* Process all complete pipelined requests already buffered for the client.
*  Stop if a request starts an asynchronous CGI job. We must preserve request
*  order, so later pipelined responses must not be sent before the CGI response.
*  Otherwise, a later request could close the connection before the CGI job
*  finishes, causing the CGI response to be lost.
*  Once the CGI response is ready, this function is called again to continue
*  processing the remaining pipelined requests.*/

void ClientConnectionHandler::_drainClientBuffer(int client_fd) {
    std::map<int, std::string>& clientBuffers = _socket_manager.getClientBuffers();
    std::map<int, std::string>::iterator it = clientBuffers.find(client_fd);
    if (it == clientBuffers.end()) {
        return;
    }
    std::string& clientBuffer = it->second;

    while (!clientBuffer.empty()) {
        size_t requestEnd = HttpProtocolUtils::findFirstRequestEnd(clientBuffer);

        if (requestEnd == 0) {
            // No complete request found; wait for more data
            break;
        }

        // Extract the first complete request
        std::string request = clientBuffer.substr(0, requestEnd);

        // Process this request and generate response
        std::string response = _handleHttpRequest(request, client_fd);

        // Append response to the response buffer
        if (!response.empty()) {
            _socket_manager.appendResponseBuffer(client_fd, response);
        }

        // Remove processed request from client buffer
        clientBuffer = clientBuffer.substr(requestEnd);

        // This request (and its 100-continue, if any) is done; a later
        // pipelined request on the same connection gets a clean slate.
        _socket_manager.clearContinueSent(client_fd);

        // If this request just kicked off an async CGI job, its response
        // isn't ready yet! Stop here so we don't process (and possibly
        // answer/close on) a later pipelined request out of order.
        if (_cgi_session_manager.hasJobFor(client_fd)) {
            break;
        }
    }

    // If we accumulated any responses, set EPOLLOUT flag for sending
    std::map<int, std::string>& responses = _socket_manager.getResponseBuffers();
    if (responses.find(client_fd) != responses.end() && !responses[client_fd].empty()) {
        _epoll.modifyFd(client_fd, EPOLLIN | EPOLLOUT);
    }
}


void ClientConnectionHandler::resumePipelinedRequests(int client_fd) {
    _drainClientBuffer(client_fd);
}

/*Handles sending the response to the client on EPOLLOUT.
* Since the socket is non blocking, the response may be sent in parts.
* Keep any unsent data in the buffer and continue on the next EPOLLOUT.
* No buffer: stop watching EPOLLOUT.
* Write error: close and cleanup.
* Full response sent: clear the buffer and close if keep alive is not enabled.
* Partial write: keep the remaining data and wait for the next EPOLLOUT.
  */

void ClientConnectionHandler::handleClientWrite(int client_fd) {
    std::map<int, std::string>& responses = _socket_manager.getResponseBuffers();
    std::map<int, std::string>::iterator it = responses.find(client_fd);

    // No pending response to send, this shouldn't happen if epoll flags are correct.
    // Remove EPOLLOUT flag to avoid unnecessary wakeups
    if (it == responses.end()) {
        _epoll.modifyFd(client_fd, EPOLLIN);
        return;
    }

    const std::string& response = it->second;
    // Attempt to send the entire response (may send partially due to non-blocking I/O)
    ssize_t sent = _socket_manager.writeToClient(client_fd, response.c_str(), response.size());

    // Case 1: Write error (socket temporarily unavailable or broken)
    if (sent < 0) {
        std::cerr << "Write error on fd " << client_fd << std::endl;
        _epoll.removeFd(client_fd);
        _cgi_session_manager.cleanupJob(client_fd);
        _socket_manager.closeConnection(client_fd);
        return;
    }
    // sent == 0 can be treated as peer closed connection
    if (sent == 0) {
        _epoll.removeFd(client_fd);
        _socket_manager.closeConnection(client_fd);
        return;
    }
    // Case 2: Full response successfully sent to client
    else if (sent >= static_cast<ssize_t>(response.size())) {
        _socket_manager.clearResponseBuffer(client_fd);
        // If server decided to close after write, close connection; otherwise keep it open for keep-alive
        bool closeAfter = _socket_manager.shouldCloseAfterWrite(client_fd);
        _socket_manager.clearCloseAfterWrite(client_fd);
        if (closeAfter) {
            _epoll.removeFd(client_fd);
            _cgi_session_manager.cleanupJob(client_fd);
            _socket_manager.closeConnection(client_fd);
        } else {
            // keep connection open: switch back to EPOLLIN only
            _epoll.modifyFd(client_fd, EPOLLIN);
        }
    }
    // Case 3: Partial write - only part of the response was sent
    else {
        // Update buffer to contain only the unsent portion
        // The remainder will be sent on the next EPOLLOUT event
        responses[client_fd] = response.substr(sent);
        // Keep EPOLLOUT flag to continue sending when socket is ready again
    }
}

/* Handles client errors and unexpected disconnections reported by epoll.
* On EPOLLERR or EPOLLHUP, the connection is already broken, so we remove
* the client from epoll and clean up all related resources.
* No recovery or response is attempted because the connection is no longer usable.
*/

void ClientConnectionHandler::handleClientError(int client_fd) {
    std::cerr << "Error event on fd " << client_fd << std::endl;
    _epoll.removeFd(client_fd);
    _cgi_session_manager.cleanupJob(client_fd);
    _socket_manager.closeConnection(client_fd);
}
