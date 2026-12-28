#ifndef FILESERVER_HPP
#define FILESERVER_HPP

#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <ctime>
#include <sstream>
#include <fstream>

#include "../config/ConfigFile.hpp"
#include "../http/request.hpp"
#include "../http/response.hpp"
#include "ErrorHandler.hpp"

class FileServer {
    private:
        ErrorHandler& _err;

        std::string _resolvePath(const std::string& uri,
                                 const LocationConfig& loc) const;
        std::string _normalizePath(const std::string& rawPath) const;
        bool _isSafePath(const std::string& root, const std::string& path,
                         std::string& canonical) const;
        Response _autoindex(const std::string& fsPath,
                            const std::string& uri) const;
        std::string _readFile(const std::string& path) const;
        std::string _mimeType(const std::string& path) const;
        std::string _parseBoundary(const std::string& contentType) const;
        std::string _extensionForContentType(const std::string& contentType) const;
        Response _handleRawUpload(const Request& req, const LocationConfig& loc,
                                  const std::string& contentType) const;

    public:
        FileServer(ErrorHandler& err);

        Response serve(const Request& req, const LocationConfig& loc) const;
        Response handleUpload(const Request& req,
                              const LocationConfig& loc) const;
};

#endif
