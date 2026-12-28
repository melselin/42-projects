#include "../../includes/routing/CgiHandler.hpp"

#include <cctype>
#include <cstdlib>
#include <sstream>
#include <unistd.h>

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Constructors & Destructors  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/
CgiHandler::CgiHandler() {
}

CgiHandler::~CgiHandler() {
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Helpers: Script  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Helper to strip the query string
std::string CgiHandler::_urlPath(const std::string& url) const {
    size_t q = url.find('?');
    if (q == std::string::npos)
        return (url);
    return (url.substr(0, q));
}

// Strips path prefix and appends the remainder to root
std::string CgiHandler::_resolveScript(const std::string& url,
                                       const LocationConfig& loc) const {
    std::string urlPath = _urlPath(url);
    std::string remainder;
    if (urlPath.size() >= loc.path.size()) {
        remainder = urlPath.substr(loc.path.size());
    }
    std::string root = loc.root;
    if (!root.empty() && root[root.size() - 1] == '/')
        root.erase(root.size() - 1);
    if (!remainder.empty() && remainder[0] != '/')
        return (root + "/" + remainder);
    return (root + remainder);
}

std::string CgiHandler::_extension(const std::string& path) const {
    std::string p = _urlPath(path);
    size_t dot = p.rfind('.');
    if (dot == std::string::npos)
        return ("");
    size_t slash = p.rfind('/');
    if (slash != std::string::npos && dot < slash)
        return ("");
    return (p.substr(dot));
}

bool CgiHandler::_locateScript(const std::string& urlPath,
                                const std::map<std::string, std::string>& cgiExt,
                                size_t& scriptEnd) const {
    size_t pos = 1;  // start after the leading '/'
    while (pos <= urlPath.size()) {
        size_t next = urlPath.find('/', pos);
        std::string candidate = (next == std::string::npos) ? urlPath : urlPath.substr(0, next);
        std::string ext = _extension(candidate);
        if (!ext.empty() && cgiExt.find(ext) != cgiExt.end()) {
            scriptEnd = candidate.size();
            return (true);
        }
        if (next == std::string::npos)
            break;
        pos = next + 1;
    }
    return (false);
}

std::string CgiHandler::_queryString(const std::string& url) const {
    size_t q = url.find('?');
    if (q == std::string::npos)
        return ("");
    return (url.substr(q + 1));
}

const std::string* CgiHandler::_findHeaderValue(const std::map<std::string, std::string>& headers,
                                                 const std::string& name) {
    for (std::map<std::string, std::string>::const_iterator it = headers.begin();
         it != headers.end(); ++it) {
        if (it->first.size() != name.size())
            continue;
        bool match = true;
        for (size_t i = 0; i < name.size(); ++i) {
            if (tolower(static_cast<unsigned char>(it->first[i])) !=
                tolower(static_cast<unsigned char>(name[i]))) {
                match = false;
                break;
            }
        }
        if (match)
            return (&it->second);
    }
    return (NULL);
}

/*

* Resolves the configured interpreter path to an executable one.
* The configured path may not exist on every machine, so we also check PATH
* for a working interpreter. This is necessary because execve() does not
* search PATH by itself.
  */

std::string CgiHandler::_resolveInterpreter(const std::string& configuredPath) const {
    // Fast path: the configured path already works, use it as-is.
    if (access(configuredPath.c_str(), X_OK) == 0) {
        return (configuredPath);
    }

    // Fall back to searching PATH for the interpreter's basename.
    std::string name = configuredPath;
    size_t slash = name.find_last_of('/');
    if (slash != std::string::npos) {
        name = name.substr(slash + 1);
    }
    if (name.empty()) {
        return (configuredPath);
    }

    const char* pathEnv = std::getenv("PATH");
    if (pathEnv == NULL) {
        return (configuredPath);
    }

    std::string paths(pathEnv);
    size_t start = 0;
    while (start <= paths.size()) {
        size_t end = paths.find(':', start);
        if (end == std::string::npos) {
            end = paths.size();
        }
        std::string dir = paths.substr(start, end - start);
        if (!dir.empty()) {
            std::string candidate = dir;
            if (candidate[candidate.size() - 1] != '/') {
                candidate += "/";
            }
            candidate += name;
            if (access(candidate.c_str(), X_OK) == 0) {
                return (candidate);
            }
        }
        start = end + 1;
    }

    // Nothing found on this machine either: return the original path so
    // the caller's normal execve-failure handling (500 response) kicks in.
    return (configuredPath);
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  CGI Request Preparation  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

bool CgiHandler::isCgiUrl(const std::string& url, const std::map<std::string, std::string>& cgiExt) const {
    size_t scriptEnd;
    return (_locateScript(_urlPath(url), cgiExt, scriptEnd));
}

bool CgiHandler::prepare(const Request& req, const LocationConfig& loc, CgiPlan& plan) const {
    std::string fullUrlPath = _urlPath(req.url);
    size_t scriptEnd;
    if (!_locateScript(fullUrlPath, loc.cgi_ext, scriptEnd)) {
        return (false);
    }

    plan.urlPath = fullUrlPath.substr(0, scriptEnd);
    plan.pathInfo = fullUrlPath.substr(scriptEnd);
    plan.fullPath = fullUrlPath;

    std::string ext = _extension(plan.urlPath);
    std::map<std::string, std::string>::const_iterator it = loc.cgi_ext.find(ext);
    if (it == loc.cgi_ext.end()) {
        // Unreachable in practice: _locateScript only matches extensions
        // that are already in cgiExt. Kept as a defensive guard.
        return (false);
    }

    plan.interpreterPath = _resolveInterpreter(it->second);
    plan.queryString = _queryString(req.url);
    plan.scriptPath = _resolveScript(plan.urlPath, loc);

    plan.documentRoot = loc.root;
    if (!plan.documentRoot.empty() && plan.documentRoot[plan.documentRoot.size() - 1] == '/') {
        plan.documentRoot.erase(plan.documentRoot.size() - 1);
    }

    size_t slash = plan.scriptPath.find_last_of('/');
    if (slash != std::string::npos) {
        plan.scriptDir = plan.scriptPath.substr(0, slash);
        plan.scriptFile = plan.scriptPath.substr(slash + 1);
    } else {
        plan.scriptDir = ".";
        plan.scriptFile = plan.scriptPath;
    }

    return (true);
}

std::vector<std::string> CgiHandler::buildEnv(const Request& req,
                                              const ServerConfig& scfg,
                                              const CgiPlan& plan,
                                              const std::string& absoluteScriptPath) const {
    std::vector<std::string> env;

    // Base CGI variables
    env.push_back("REQUEST_METHOD=" + req.method);
    env.push_back("QUERY_STRING=" + plan.queryString);
    env.push_back("REQUEST_URI=" + req.url);
    env.push_back("GATEWAY_INTERFACE=CGI/1.1");
    env.push_back("SERVER_PROTOCOL=HTTP/1.1");
    env.push_back("SERVER_SOFTWARE=webserv/1.0");
    env.push_back("SERVER_NAME=" + scfg.host);

    std::ostringstream port;
    port << scfg.port;
    env.push_back("SERVER_PORT=" + port.str());

    // Script variables
    env.push_back("SCRIPT_FILENAME=" + absoluteScriptPath);
    env.push_back("SCRIPT_NAME=" + plan.urlPath);
    env.push_back("PATH_INFO=" + plan.pathInfo);
    // PATH_TRANSLATED: filesystem equivalent of PATH_INFO, per CGI/1.1.
    // Empty PATH_INFO -> empty PATH_TRANSLATED, same as most real servers.
    if (!plan.pathInfo.empty()) {
        env.push_back("PATH_TRANSLATED=" + plan.documentRoot + plan.pathInfo);
    }
    env.push_back("DOCUMENT_ROOT=" + plan.documentRoot);

    // Content-Type
    const std::string* type = _findHeaderValue(req.headerMap, "Content-Type");
    env.push_back("CONTENT_TYPE=" + (type ? *type : ""));

    // Content-Length
    std::ostringstream length;
    length << req.body.size();
    env.push_back("CONTENT_LENGTH=" + length.str());


    for (std::map<std::string, std::string>::const_iterator it = req.headerMap.begin();
         it != req.headerMap.end(); ++it) {
        const std::string& name = it->first;
        bool isContentType = (name.size() == 12);
        bool isContentLength = (name.size() == 14);
        if (isContentType || isContentLength) {
            std::string lower = name;
            for (size_t i = 0; i < lower.size(); ++i)
                lower[i] = static_cast<char>(tolower(static_cast<unsigned char>(lower[i])));
            if (lower == "content-type" || lower == "content-length")
                continue;
        }

        std::string envName = "HTTP_";
        envName.reserve(5 + name.size());
        for (size_t i = 0; i < name.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(name[i]);
            if (std::isalnum(c))
                envName += static_cast<char>(toupper(c));
            else
                envName += '_';
        }

        std::string value = it->second;
        if (!value.empty() && value[0] == ' ')
            value.erase(0, 1);

        env.push_back(envName + "=" + value);
    }

    env.push_back("REMOTE_ADDR=127.0.0.1");

/*
* php-cgi requires REDIRECT_STATUS when force-cgi-redirect is enabled.
* Without it, php-cgi refuses to run the script correctly.
* Any non empty value works, and 200 is the conventional choice.
*/
    env.push_back("REDIRECT_STATUS=200");

    return (env);
}

std::vector<std::string> CgiHandler::buildArgv(const CgiPlan& plan) const {
    std::vector<std::string> argv;
    argv.push_back(plan.interpreterPath);
    argv.push_back(plan.scriptFile);
    return (argv);
}
