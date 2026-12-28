
#include "../../includes/http/request.hpp"
#include <cctype>

void Request::parseReqLine(int clientFd)
{
	size_t	firstSpace;
	size_t	secondSpace;

	firstSpace = requestLine.find(' ');
	secondSpace = requestLine.find(' ', firstSpace + 1);

	method = requestLine.substr(0, firstSpace);
	url = requestLine.substr(firstSpace + 1, secondSpace - firstSpace - 1);
	httpVersion = requestLine.substr(secondSpace + 1);
	
	std::cout << "[fd " << clientFd << "] Method: " << method << std::endl;
	std::cout << "[fd " << clientFd << "] URL: " << url << std::endl;
	std::cout << "[fd " << clientFd << "] Version: " << httpVersion << std::endl;
}

void Request::readRequestLine(std::string& buffer, int clientFd)
{
    size_t	index;
    size_t	position;

    index = 0;
	position = buffer.find("\r\n");

	requestLine = buffer.substr(index, position);
	std::cout << "[fd " << clientFd << "] Request line: " << requestLine << std::endl;
	parseReqLine(clientFd);
}

void Request::parseHeaders()
{
	size_t		start;
	size_t		colon;
	size_t		end;
	std::string	line;
	std::string	key;
	std::string value;

	start = 0;
	while (start < headers.size())
	{
		end = headers.find("\r\n", start);
		if (end == std::string::npos) //for the last header line
			end = headers.size();
		line = headers.substr(start, end - start);

		colon = line.find(':');
		key = line.substr(0, colon);
		value = line.substr(colon + 1);
		headerMap[key] = value;

		/*std::cout << "key: " << key << "value: " << value << std::endl;*/
		start = end + 2;
	}
}

void Request::readHeader(std::string& buffer)
{
	size_t	startPos;
	size_t	endPos;

	startPos = requestLine.length() + 2;
	endPos = buffer.find("\r\n\r\n");

	headers = buffer.substr(startPos, endPos - startPos);
	/*std::cout << "Headers: " << headers << std::endl;*/
	parseHeaders();
}

void Request::readBody(std::string& buffer, int clientFd)
{
	size_t startPos;
	static const size_t kBodyPreviewLimit = 200;

	startPos = buffer.find("\r\n\r\n");
	body = buffer.substr(startPos + 4);

	if (body.empty())
	{
		std::cout << "[fd " << clientFd << "] Body is empty" << std::endl;
		return;
	}

	std::cout << "[fd " << clientFd << "] Body: " << body.size() << " byte(s)" << std::endl;

	std::map<std::string, std::string>::const_iterator it = headerMap.find("Content-Type");
	bool isMultipart = (it != headerMap.end() && it->second.find("multipart/") != std::string::npos);

	if (!isMultipart && body.size() <= kBodyPreviewLimit)
	{
		bool printable = true;
		for (size_t i = 0; i < body.size() && printable; ++i)
		{
			unsigned char c = static_cast<unsigned char>(body[i]);
			if (!std::isprint(c) && c != '\n' && c != '\r' && c != '\t')
				printable = false;
		}
		if (printable)
			std::cout << "[fd " << clientFd << "] Body preview: " << body << std::endl;
	}
}

void Request::printHeaderMap()
{
	std::map<std::string, std::string>::iterator it;

    it = headerMap.begin();

    while (it != headerMap.end())
    {
        std::cout << it->first << " : " << it->second << std::endl;
        ++it;
    }
}

bool Request::detectError(Response& response)
{
	if (response.statusCode >= 400)
	{
		std::cout << "Error response: " << response.responseBuilder() << std::endl;
		return (true);
	}
	return (false);
}

void Request::readRequest(std::string& buffer, int clientFd)
{

	readRequestLine(buffer, clientFd); // Request Line
	Response reqLineError = validRequestLine();
    if (reqLineError.statusCode >= 400)
	{
		errorResponse = reqLineError;
        return;
	}
	readHeader(buffer);		// Header

	Response hostError = validHostHeader();
	if (hostError.statusCode >= 400)
	{
		errorResponse = hostError;
		return;
	}

	readBody(buffer, clientFd); 		// Body
	
	std::cout << "[fd " << clientFd << "] Headers:" << std::endl;
	printHeaderMap();

}
