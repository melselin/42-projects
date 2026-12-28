
#include "../../includes/http/response.hpp"
#include <ctime>

Response::Response() : statusCode(0)
{
	httpVersion = "";
	reasonPhrase = "";
	body = "";
}

// RFC 7231 (section 7.1.1.2) requires origin servers to send a Date header
// on every response with a status other than 1xx or 5xx, and recommends it
// even then; browsers and HTTP client libraries commonly expect it to be
// present. Format is the fixed-width IMF-fixdate, e.g.
// "Tue, 15 Nov 1994 08:12:31 GMT".
static std::string httpDateNow()
{
	std::time_t now = std::time(NULL);
	std::tm tmResult;
	gmtime_r(&now, &tmResult);

	char buf[30];
	std::strftime(buf, sizeof(buf), "%a, %d %b %Y %H:%M:%S GMT", &tmResult);
	return (std::string(buf));
}

void Response::setResponseHeaders()
{
	std::map<std::string, std::string>::iterator it;

	it = headerMap.find("Content-Length");
	if (it == headerMap.end()) //if it didn't find the element
	{
		std::stringstream ss;
		ss << body.size();
		headerMap["Content-Length"] = ss.str();		
	}

	it = headerMap.find("Date");
	if (it == headerMap.end())
	{
		headerMap["Date"] = httpDateNow();
	}
}

std::string Response::responseBuilder(bool suppressBody)
{
	std::string response;
	std::stringstream ss;
	std::map<std::string, std::string>::iterator it;

	/*setting automatic headers*/
	setResponseHeaders();
	/*building and appending status line*/
	response += httpVersion;
	response += ' ';
	ss << statusCode;
    response += ss.str();
	response += ' ';
	response += reasonPhrase;
	response += "\r\n";
	/*appending headers*/
	it = headerMap.begin();
	while (it != headerMap.end())
	{
		response += it->first;
		response += ": ";
		response += it->second;
		response += "\r\n";
		it++;
	}
	/*add empty line*/
	response += "\r\n";
	/*appending body (omitted for HEAD requests, Content-Length stays intact)*/
	if (!suppressBody)
		response += body;
	return (response);
}
