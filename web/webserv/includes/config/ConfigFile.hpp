#ifndef CONFIGFILE_HPP
#define CONFIGFILE_HPP

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <vector>

#include "utils.hpp"

struct Token {
        std::string value;
        int line;
};

// one location {} block
struct LocationConfig {
        std::string path;   // uri
        std::string root;   // root directory
        std::string index;  // overrides the index in server block
        std::string upload_store;
        std::map<std::string, std::string>
            cgi_ext;  // maps extension string to path
        std::vector<std::string> allow_methods;  // GET, POST, DELETE
        bool autoindex;                          // 'on' or 'off'

        // try_files
        int redirect_code; // 0 means no redirect
        std::string redirect_uri;
        size_t client_max_body_size;  // 0 means use server-level default
        LocationConfig() : autoindex(false), redirect_code(0), client_max_body_size(0) {
        }

        bool methodAllowed(const std::string& method) const;
};

// one server {} block
struct ServerConfig {
        int port;                 // multiple ports
        std::string server_name;  // wildcard names
        std::string host;
        std::string root;
        std::string index;
        std::vector<LocationConfig> locations;
        size_t client_max_body_size;  // K M G suffixes
        std::map<int, std::string> error_page;

        ServerConfig()
            : port(0),
              host("0.0.0.0"),
              root("./www"),
              index("index.html"),
              client_max_body_size(1048576) {
        }  // sets default values

        const LocationConfig* matchLocation(const std::string& uri) const;// change to match_location since not a member function?
};

enum BlockContext { CONTEXT_TOP, CONTEXT_SERVER, CONTEXT_LOCATION };

class ConfigFile {
    private:
        std::vector<ServerConfig> _servers;
        std::vector<std::string> _errors;

        std::string _expectValue(const std::vector<Token>& tokens, size_t& i);
        void _expectSemicolon(const std::vector<Token>& tokens, size_t& i);
        bool _isValidMethod(const std::string& method);
        size_t _parseBodySize(const std::string& value, int line);
        bool _isValidErrorCode(int code);
        bool _parseStrictInt(const std::string& value, int& outValue) const;

        std::vector<Token> _configTokenizer(const std::string& filePath);
        ServerConfig _parseServer(const std::vector<Token>& tokens, size_t& i);
        LocationConfig _parseLocation(const std::vector<Token>& tokens,
                                      size_t& i);

    public:
        explicit ConfigFile(const std::string& path);
        ~ConfigFile();

        const std::vector<ServerConfig>& getServers() const {
            return (_servers);
        }
};

#endif
