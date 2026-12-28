#ifndef CGIHANDLER_HPP
#define CGIHANDLER_HPP

#include <string>
#include <vector>

#include "../config/ConfigFile.hpp"
#include "../http/request.hpp"


struct CgiPlan {
    std::string interpreterPath;
    std::string scriptPath;  // resolved path to the script (root + remainder)
    std::string scriptDir;   // directory containing the script
    std::string scriptFile;  // script filename only (relative to scriptDir)
    std::string urlPath;     // script's own url path (query string AND path info stripped)
    std::string pathInfo;    // CGI/1.1 PATH_INFO: extra path segments after the script name
    std::string fullPath;    // full decoded request path (urlPath + pathInfo, no query string)
    std::string queryString;
    std::string documentRoot;  // location root, trailing slash stripped
};

class CgiHandler {
    private:
        std::string _urlPath(const std::string& url) const;
        std::string _resolveScript(const std::string& url, const LocationConfig& loc) const;
        std::string _extension(const std::string& path) const;
        std::string _queryString(const std::string& url) const;

        bool _locateScript(const std::string& urlPath,
                            const std::map<std::string, std::string>& cgiExt,
                            size_t& scriptEnd) const;

        std::string _resolveInterpreter(const std::string& configuredPath) const;
        static const std::string* _findHeaderValue(const std::map<std::string, std::string>& headers,
                                                    const std::string& name);

    public:
        CgiHandler();
        ~CgiHandler();

        bool isCgiUrl(const std::string& url, const std::map<std::string, std::string>& cgiExt) const;


        bool prepare(const Request& req, const LocationConfig& loc, CgiPlan& plan) const;


        std::vector<std::string> buildEnv(const Request& req,
                                          const ServerConfig& scfg,
                                          const CgiPlan& plan,
                                          const std::string& absoluteScriptPath) const;

        std::vector<std::string> buildArgv(const CgiPlan& plan) const;
};

#endif
