#ifndef REQUEST_HPP
# define REQUEST_HPP

#include <iostream>
#include <string>
#include <vector>
#include <map>

#include "response.hpp"
#include "../routing/ErrorHandler.hpp"

class Request {

	private:
		ErrorHandler	_error_handler;

	public:
		std::string		requestLine;
		std::string		method; 
		std::string		url;
		std::string		httpVersion;

		std::string		headers;
		std::string		body;

		std::map<std::string, std::string> headerMap;
		Response		errorResponse;


		Response validMethod();
		Response validUrl();
		Response validHttpVersion();
		Response validRequestLine();
		Response validHostHeader();
		Response checkMethodSupported();

		void parseReqLine(int clientFd);
		void readRequestLine(std::string& buffer, int clientFd);
		void parseHeaders();
		void readHeader(std::string& buffer);
		void readBody(std::string& buffer, int clientFd);
		void printHeaderMap();
		bool detectError(Response &response);
		void readRequest(std::string& buffer, int clientFd);
};

#endif
