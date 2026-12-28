#ifndef ROUTER_HPP
#define ROUTER_HPP

#include <algorithm>

#include "../config/ConfigFile.hpp"  // ServerConfig struct
#include "../http/request.hpp"
#include "../http/response.hpp"
#include "ErrorHandler.hpp"
#include "FileServer.hpp"


class Router {
    private:
        const ServerConfig& _scfg;
        ErrorHandler& _err;
        FileServer _fs;

        bool _bodyTooLarge(const Request& req, const LocationConfig* loc) const;

    public:
        Router(const ServerConfig& scfg, ErrorHandler& err);
        ~Router();

        Response handle(const Request& req) const;
};

#endif
