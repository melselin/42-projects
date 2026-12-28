#ifndef RESPONSE_HPP
# define RESPONSE_HPP

#include <iostream>
#include <string>
#include <sstream>  
#include <map>

class Response {

    public:
        Response();

        std::string     httpVersion;
        int             statusCode;
        std::string     reasonPhrase;

        std::map<std::string, std::string> headerMap;
        std::string     body;

        void setResponseHeaders();
        std::string responseBuilder(bool suppressBody = false);

};

#endif
