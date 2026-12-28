#include "../../includes/http/request.hpp"
#include "../../includes/http/response.hpp"
#include "../../includes/routing/Router.hpp"
#include <cctype>
#include <map>

// A method token is valid per RFC 7230 (method = token) if it is non-empty
// and made up only of token characters (here: no spaces/control chars, since
// the request-line parser already splits on the first space to extract it).
static bool isValidMethodToken(const std::string& method)
{
    if (method.empty())
        return (false);
    for (size_t i = 0; i < method.size(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(method[i]);
        if (c <= 0x20 || c == 0x7f)
            return (false);
    }
    return (true);
}

// Only checks that the method LOOKS like a syntactically valid token.
Response Request::validMethod()
{
    Response resp;
    if (!isValidMethodToken(method))
    {
        resp = _error_handler.make(400, "Bad Request");
        resp.setResponseHeaders();
        std::cout << "INVALID METHOD!" << std::endl;//test to debug
        return (resp);
    }
    return (resp);
}

// Called only after method, URL and HTTP-version have all been confirmed
// syntactically valid.
Response Request::checkMethodSupported()
{
    Response resp;
    if (method != "GET" && method != "POST" && method != "DELETE" && method != "HEAD")
    {
        resp = _error_handler.make(501, "Not Implemented");
        resp.setResponseHeaders();
        std::cout << "UNSUPPORTED METHOD!" << std::endl;//test to debug
        return (resp);
    }
    return (resp);
}

Response Request::validUrl()
{
	Response resp;
	if (url.empty())
	{
        resp = _error_handler.make(400, "Bad Request");
        resp.setResponseHeaders();
        std::cout << "EMPTY URL!" << std::endl;//test to debug
        return (resp);
	}
    if (url[0] != '/')
    {
        resp = _error_handler.make(400, "Bad Request");
        resp.setResponseHeaders();
        std::cout << "INVALID URL!" << std::endl;//test to debug
        return (resp);
    }
    return (resp);
}

Response Request::validHttpVersion()
{
    Response resp;

    if (httpVersion.empty())
    {
        resp = _error_handler.make(400, "Bad Request");
		resp.setResponseHeaders();
		std::cout << "EMPTY HTTP!" << std::endl; //test to debug
		return (resp);
    }

    if (httpVersion != "HTTP/1.1" && httpVersion != "HTTP/1.0")
    {
        resp = _error_handler.make(400, "Bad Request");
		resp.setResponseHeaders();
		std::cout << "INVALID HTTP VERSION!" << std::endl; //test to debug
		return (resp);
    }
    return (resp);
}


static bool hasHostHeaderCI(const std::map<std::string, std::string>& headerMap)
{
    for (std::map<std::string, std::string>::const_iterator it = headerMap.begin();
         it != headerMap.end(); ++it)
    {
        if (it->first.size() != 4)
            continue;
        bool match = true;
        static const char hostLower[4] = {'h', 'o', 's', 't'};
        for (size_t i = 0; i < 4 && match; ++i)
        {
            if (std::tolower(static_cast<unsigned char>(it->first[i])) != hostLower[i])
                match = false;
        }
        if (match)
            return true;
    }
    return false;
}

Response Request::validHostHeader()
{
    Response resp;

    if (httpVersion == "HTTP/1.1" && !hasHostHeaderCI(headerMap))
    {
        resp = _error_handler.make(400, "Bad Request");
        resp.setResponseHeaders();
        std::cout << "MISSING HOST HEADER!" << std::endl;//test to debug
        return (resp);
    }
    return (resp);
}

Response Request::validRequestLine()
{
    Response resp;

    resp = validMethod();
    if (resp.statusCode >= 400)
    {
        return (resp);
    }
    resp = validUrl();
    if (resp.statusCode >= 400)
    {
        return (resp);
    }
	resp = validHttpVersion();
	if (resp.statusCode >= 400)
	{
		return (resp);
	}
    // Only once method/URL/HTTP-version are all confirmed syntactically
    // valid do we ask whether this specific method is one we implement.
    resp = checkMethodSupported();
    if (resp.statusCode >= 400)
    {
        return (resp);
    }
    return (resp);
}
