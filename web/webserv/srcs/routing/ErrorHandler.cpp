#include "../../includes/routing/ErrorHandler.hpp"

ErrorHandler::ErrorHandler() : _scfg(NULL) {
}

void ErrorHandler::setServerConfig(const ServerConfig* scfg) {
    _scfg = scfg;
}

std::string ErrorHandler::reasonPhrase(int code) const {
    switch (code) {
        case 200:
            return ("OK");
        case 201:
            return ("Created");
        case 202:
            return ("Accepted");
        case 204:
            return ("No Content");
        case 300:
            return ("Multiple Choices");
        case 301:
            return ("Moved Permanently");
        case 302:
            return ("Found");
        case 303:
            return ("See Other");
        case 304:
            return ("Not Modified");
        case 305:
            return ("Use Proxy");
        case 307:
            return ("Temporary Redirect");
        case 308:
            return ("Permanent Redirect");
        case 400:
            return ("Bad Request");
        case 401:
            return ("Unauthorized");
        case 403:
            return ("Forbidden");
        case 404:
            return ("Not Found");
        case 405:
            return ("Method Not Allowed");
        case 410:
            return ("Gone");
        case 411:
            return ("Length Required");
        case 413:
            return ("Content Too Large");
        case 500:
            return ("Internal Server Error");
        case 501:
            return ("Not Implemented");
        case 503:
            return ("Service Unavailable");
        default:
            return ("Unknown");
    }
}

// just pass the error code and based on that, return the associated reason
// string
Response ErrorHandler::make(const int code, const std::string& customReason) const {
    return _makeFor(code, customReason, _scfg);
}

Response ErrorHandler::makeForServer(const int code, const std::string& customReason,
                                     const ServerConfig& scfg) const {
    return _makeFor(code, customReason, &scfg);
}

Response ErrorHandler::_makeFor(const int code, const std::string& customReason,
                                const ServerConfig* scfg) const {
    std::string reason = customReason.empty() ? reasonPhrase(code) : customReason;
    Response res;
    res.httpVersion = "HTTP/1.1";
    res.statusCode = code;
    res.reasonPhrase = reason;
    if (scfg != NULL) {
        std::map<int, std::string>::const_iterator it = scfg->error_page.find(code);
        if (it != scfg->error_page.end()) {
            std::string pagePath = scfg->root + it->second;
            std::ifstream page(pagePath.c_str(), std::ios::in | std::ios::binary);
            if (page) {
                res.body.assign(std::istreambuf_iterator<char>(page),
                                std::istreambuf_iterator<char>());
                res.headerMap["Content-Type"] = "text/html";
                return (res);
            }
        }
    }
    res.body = "<html><body><h1>" + reason + "</h1></body></html>";
    res.headerMap["Content-Type"] = "text/html";
    return (res);
}
