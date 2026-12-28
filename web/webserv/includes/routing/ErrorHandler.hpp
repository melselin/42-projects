#ifndef ERRORHANDLER_HPP
# define ERRORHANDLER_HPP

#include "../config/ConfigFile.hpp"
#include "../http/response.hpp"
#include <string>

class ErrorHandler {
    private:
        const ServerConfig* _scfg;
        Response _makeFor(const int code, const std::string& customReason,
                          const ServerConfig* scfg) const;
    public:
        ErrorHandler();
        void setServerConfig(const ServerConfig* scfg);
        Response make(const int code, const std::string& customReason = "") const;

        Response makeForServer(const int code, const std::string& customReason,
                               const ServerConfig& scfg) const;
        std::string reasonPhrase(int code) const;
};

#endif
