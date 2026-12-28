#include "../../includes/config/ConfigFile.hpp"

#include <cerrno>

#include "../../includes/config/utils.hpp"

// Tokenizes the config file. Parses the tokens and stores the blocks and directives into structs after validation.

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Constructors & Destructors  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

ConfigFile::ConfigFile(const std::string& path) {
    std::vector<Token> tokens = _configTokenizer(path);
    // parse server block
    for (size_t i = 0; i < tokens.size(); i++) {
        if (tokens[i].value == "server") {
            _servers.push_back(_parseServer(tokens, i));
        } else {
            throw std::runtime_error("Fatal error: Unexpected token '" + tokens[i].value +
                                     "' on line: " + itoa_s(tokens[i].line));
        }
    }
    // apply inheritance
    for (size_t i = 0; i < _servers.size(); i++) {
        for (size_t j = 0; j < _servers[i].locations.size(); j++) {
            LocationConfig& loc = _servers[i].locations[j];
            if (loc.root.empty())
                loc.root = _servers[i].root;
            if (loc.index.empty())
                loc.index = _servers[i].index;
        }
    }
    // validate after the parsing
    if (_servers.empty())
        throw std::runtime_error("Fatal error: config file must contain at least one server block.");
    for (size_t i = 0; i < _servers.size(); i++) {
        if (_servers[i].port == 0)
            throw std::runtime_error("Fatal error: server block " + itoa_s(i + 1) + " has no 'listen' directive.");
    }
    if (!_errors.empty()) {
        std::string message = "Config file errors:\n";
        for (size_t i = 0; i < _errors.size(); i++) {
            message += " - " + _errors[i] + "\n";
        }
        throw std::runtime_error(message);
    }
}

ConfigFile::~ConfigFile() {
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Helper Functions  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Expect a value after a directive
std::string ConfigFile::_expectValue(const std::vector<Token>& tokens,
                                     size_t& i) {
    i++;  // check next token
    if (i >= tokens.size()) {
        throw std::runtime_error("Fatal error: Unexpected EOF.");
    }
    if (tokens[i].value == ";" || tokens[i].value == "{" ||
        tokens[i].value == "}") {
        _errors.push_back("Invalid token on line: " +
                                 itoa_s(tokens[i].line));
        while (i < tokens.size() && tokens[i].value != ";") {
            i++;
        }
    }
    return (tokens[i].value);
}

// Check next token for semicolon
void ConfigFile::_expectSemicolon(const std::vector<Token>& tokens, size_t& i) {
    int expectedLine = tokens[i].line;
    i++;
    if (i >= tokens.size()) {
        throw std::runtime_error("Fatal error: Unexpected EOF.");
    }
    if (tokens[i].value != ";") {
        _errors.push_back("Missing ';' on line: " +
                                 itoa_s(expectedLine));
        while (i < tokens.size() && tokens[i].value != ";") {
            i++;
        }
    }
}

// Whitelist against allowed methods
bool ConfigFile::_isValidMethod(const std::string& method) {
    return (method == "GET" || method == "POST" || method == "DELETE");
}

// Whitelist against allowed error_codes
bool ConfigFile::_isValidErrorCode(int code) {
    return (code == 400 || code == 401 || code == 403 || code == 404 ||
            code == 405 || code == 408 || code == 413 || code == 500 ||
            code == 502 || code == 503 || code == 504);
}

// Strictly parses a non-negative decimal integer. Used for 'listen',
// 'error_page' codes and 'return' codes, replacing atoi() so overflow and
// trailing-garbage input (e.g. "80abc") are detected instead of silently
// producing an unrelated value or undefined behaviour.
bool ConfigFile::_parseStrictInt(const std::string& value, int& outValue) const {
    if (value.empty()) {
        return (false);
    }
    for (size_t i = 0; i < value.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(value[i]))) {
            return (false);
        }
    }

    errno = 0;
    char* endPtr = NULL;
    long n = strtol(value.c_str(), &endPtr, 10);
    if (errno == ERANGE || *endPtr != '\0') {
        return (false);
    }
    // strtol()'s range (long) can be wider than int on common 64-bit
    // platforms, so a value can pass ERANGE but still overflow int.
    if (n > INT_MAX) {
        return (false);
    }

    outValue = static_cast<int>(n);
    return (true);
}

// Client max body size + pass the line
size_t ConfigFile::_parseBodySize(const std::string& value, int line) {
    if (value.empty()) {
        _errors.push_back(
            "Empty value for 'client_max_body_size' directive on line: " +
            itoa_s(line));
        return (0);
    }
    char suffix = value[value.size() - 1];
    bool hasSuffix = !isdigit(suffix);
    std::string cleanValue = hasSuffix ? value.substr(0, value.size() - 1) : value;
    if (cleanValue.empty()) {
        _errors.push_back(
            "Invalid value in 'client_max_body_size' directive on line: " +
            itoa_s(line));
        return (0);
    }
    // check that each char is a digit before converting
    for (size_t i = 0; i < cleanValue.size(); i++) {
        if (!isdigit(cleanValue[i])) {
            _errors.push_back(
                "Invalid value in 'client_max_body_size' directive on line: " +
                itoa_s(line));
            return (0);
        }
    }

    size_t factor = 1;
    if (hasSuffix) {
        if (suffix == 'K') {
            factor = 1024UL;
        } else if (suffix == 'M') {
            factor = 1024UL * 1024;
        } else if (suffix == 'G') {
            factor = 1024UL * 1024 * 1024;
        } else {
            _errors.push_back(
                "Invalid suffix in 'client_max_body_size' directive on line: " +
                itoa_s(line));
            return (0);
        }
    }

    errno = 0;
    char* endPtr = NULL;
    unsigned long n = strtoul(cleanValue.c_str(), &endPtr, 10);
    if (errno == ERANGE || *endPtr != '\0') {
        _errors.push_back(
            "Value too large in 'client_max_body_size' directive on line: " +
            itoa_s(line));
        return (0);
    }

    const size_t sizeMax = static_cast<size_t>(-1);
    size_t value_n = static_cast<size_t>(n);
    if (value_n > sizeMax / factor) {
        _errors.push_back(
            "Value in 'client_max_body_size' directive is too large on line: " +
            itoa_s(line));
        return (0);
    }

    return (value_n * factor);
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Tokenizer  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Tokenizes the config file
std::vector<Token> ConfigFile::_configTokenizer(const std::string& filePath) {
    std::ifstream file(filePath.c_str());
    std::vector<Token> tokens;
    std::string line;
    std::string current;
    int lineNbr = 0;

    tokens.clear();

    if (!file.is_open()) {
        throw std::runtime_error("Could not open config file: " + filePath);
    }
    while (std::getline(file, line)) {
        lineNbr++;
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);
        // strip comments
        size_t comment = line.find('#');
        if (comment != std::string::npos) {
            line = line.substr(0, comment);
        }
        // tokenize line char by char
        for (size_t i = 0; i < line.size(); i++) {
            char c = line[i];
            if (c == '{' || c == '}' || c == ';') {
                if (!current.empty()) {
                    Token t;
                    t.value = current;
                    t.line = lineNbr;
                    tokens.push_back(t);
                    current.clear();
                }
                Token t;
                t.value = std::string(1, c);
                t.line = lineNbr;
                tokens.push_back(t);
            } else if (isspace(c)) {
                if (!current.empty()) {
                    Token t;
                    t.value = current;
                    t.line = lineNbr;
                    tokens.push_back(t);
                    current.clear();
                }
            } else {
                current += c;
            }
        }
        if (!current.empty()) {
            Token t;
            t.value = current;
            t.line = lineNbr;
            tokens.push_back(t);
            current.clear();
        }
    }
    return (tokens);
}

// compilation: g++ -std=c++98 -Iincludes -o webserv srcs/main.cpp srcs/config/ConfigFile.cpp -Wall -Wextra -Werror

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Parser  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Finds Location block, returns ServerConfig
ServerConfig ConfigFile::_parseServer(const std::vector<Token>& tokens,
                                      size_t& i) {
    // index i is pointing at the server token
    ServerConfig conf;

    i++;
    if (tokens[i].value != "{") {
        throw std::runtime_error("Fatal error: Expected '{' after 'server' on line: " +
                                 itoa_s(tokens[i].line));
    }
    i++;
    while (i < tokens.size()) {
        // check for closing brace, means the block is over
        if (tokens[i].value == "}") {
            return (conf);
        } else if (tokens[i].value == "server_name") {
            conf.server_name = _expectValue(tokens, i);
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "listen") {
            std::string portStr = _expectValue(tokens, i);
            int port = 0;
            if (!_parseStrictInt(portStr, port)) {
                _errors.push_back("Invalid port value '" + portStr +
                                  "' on line: " + itoa_s(tokens[i].line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            } else if (port < 1 || port > 65535) {
                _errors.push_back("Port out of range '" + portStr + "' on line: " + itoa_s(tokens[i].line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            }
            conf.port = port;
            _expectSemicolon(tokens, i);

        } else if (tokens[i].value == "host") {
            conf.host = _expectValue(tokens, i);
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "root") {
            conf.root = _expectValue(tokens, i);
            _expectSemicolon(tokens, i);

        } else if (tokens[i].value == "index") {
            conf.index = _expectValue(tokens, i);
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "location") {
            conf.locations.push_back(_parseLocation(tokens, i));
        } else if (tokens[i].value == "client_max_body_size") {
            std::string size = _expectValue(tokens, i);
            conf.client_max_body_size = _parseBodySize(size, tokens[i].line);
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "error_page") {
            // Collect all tokens until ; into a temporary vector
            int directive_line = tokens[i].line;
            i++;
            std::vector<std::string> parts;
            while (i < tokens.size() && tokens[i].value != ";") {
                parts.push_back(tokens[i].value);
                i++;
            }
            if (i >= tokens.size()) {
                _errors.push_back("Missing ';' after 'error_page' directive.");
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            }
            if (parts.size() < 2) {
                _errors.push_back("Directive 'error_page' requires at least one code and one URI on line: " + itoa_s(directive_line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            }
            std::string uri = parts.back();
            if (uri[0] != '/') {
                _errors.push_back("Invalid URI for 'error_page' on line: " + itoa_s(directive_line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            }
            for (size_t j = 0; j < parts.size() - 1; j++) {
                int code = 0;
                if (!_parseStrictInt(parts[j], code) || !_isValidErrorCode(code)) {
                    _errors.push_back("Invalid error code '" + parts[j] + "' on line: " + itoa_s(directive_line));
                    while (i < tokens.size() && tokens[i].value != ";") {
                        i++;
                    }
                    continue;
                }
                conf.error_page[code] = uri;
            }
        } else {
            _errors.push_back("Unknown directive on line: " +
                                     itoa_s(tokens[i].line));
            while (i < tokens.size() && tokens[i].value != ";") {
                i++;
            }
        }
        i++;
    }
    throw std::runtime_error("Fatal error: Missing '}' on line: " + itoa_s(tokens[i].line));
}

// Parses location block, returns LocationConfig
LocationConfig ConfigFile::_parseLocation(const std::vector<Token>& tokens,
                                          size_t& i) {
    // index i is pointing at the location token

    LocationConfig config;

    // extract path
    config.path = _expectValue(tokens, i);
    if (config.path[0] != '/') {
        _errors.push_back(
            "Location path needs to start with '/' on line: " +
            itoa_s(tokens[i].line));
    }
    i++;
    if (tokens[i].value != "{") {
        throw std::runtime_error("Fatal error: Expected '{' after 'location' on line: " +
                                 itoa_s(tokens[i].line));
    }
    i++;
    // loop through directives
    while (i < tokens.size()) {
        if (tokens[i].value == "}") {
            return (config);
        } else if (tokens[i].value == "root") {
            config.root = _expectValue(tokens, i);
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "index") {
            config.index = _expectValue(tokens, i);
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "upload_store") {
            config.upload_store = _expectValue(tokens, i);
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "allow_methods") {
            // collect several token until semicolon
            i++;
            while (i < tokens.size() && tokens[i].value != ";") {
                std::string method = tokens[i].value;
                std::transform(method.begin(), method.end(), method.begin(),
                               toupper);
                if (!_isValidMethod(method)) {
                    _errors.push_back(
                        "Invalid method " + method +
                        " on line: " + itoa_s(tokens[i].line));
                    while (i < tokens.size() && tokens[i].value != ";") {
                        i++;
                    }
                    break;
                }
                config.allow_methods.push_back(method);
                i++;
            }
            if (config.allow_methods.empty()) {
                _errors.push_back(
                    "At least one method is required for the 'allow_methods' "
                    "directive on line: " +
                    itoa_s(tokens[i].line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            }
        } else if (tokens[i].value == "autoindex") {
            std::string autoindex = _expectValue(tokens, i);
            if (autoindex == "on") {
                config.autoindex = true;
            } else if (autoindex == "off") {
                config.autoindex = false;
            } else {
                _errors.push_back(
                    "Only 'on' or 'off' allowed for directive 'autoindex' on "
                    "line: " +
                    itoa_s(tokens[i].line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            }
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "cgi_ext" ||
                   tokens[i].value == "cgi_extension") {
            std::string ext = _expectValue(tokens, i);
            std::string interpreter = _expectValue(tokens, i);
            if (ext[0] != '.') {
                _errors.push_back("Invalid extension format in 'cgi_ext' directive on line: " + itoa_s(tokens[i].line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            }
            if (interpreter[0] != '/') {
                _errors.push_back("Invalid path format in 'cgi_ext' directive on line: " + itoa_s(tokens[i].line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            }
            config.cgi_ext[ext] = interpreter;
            _expectSemicolon(tokens, i);
        } else if (tokens[i].value == "return") {
            std::string codeStr = _expectValue(tokens, i);
            int code = 0;
            if (!_parseStrictInt(codeStr, code) || code < 300 || code >= 400) {
                _errors.push_back("Invalid redirect code '" + codeStr + "' (must be 3xx) in 'return' directive on line: " + itoa_s(tokens[i].line));
                while (i < tokens.size() && tokens[i].value != ";") {
                    i++;
                }
            } else {
                config.redirect_code = code;
                std::string uri = _expectValue(tokens, i);
                if (uri[0] != '/') {
                    _errors.push_back("Invalid path format in 'return' directive on line: " + itoa_s(tokens[i].line));
                    while (i < tokens.size() && tokens[i].value != ";") {
                        i++;
                    }
                } else {
                    config.redirect_uri = uri;
                }
                _expectSemicolon(tokens, i);
            }
        } else if (tokens[i].value == "client_max_body_size") {
            std::string size = _expectValue(tokens, i);
            config.client_max_body_size = _parseBodySize(size, tokens[i].line);
            _expectSemicolon(tokens, i);
        } else {
            _errors.push_back("Unknown directive on line: " +
                                     itoa_s(tokens[i].line));
            while (i < tokens.size() && tokens[i].value != ";") {
                i++;
            }
        }
        i++;
    }
    throw std::runtime_error("Fatal error: Missing '}' on location block" + itoa_s(tokens[i].line));
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  ServerConfig  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// add to ServerConfig.cpp file
// Matches to the most specific location block
const LocationConfig* ServerConfig::matchLocation(const std::string& uri) const {
    const LocationConfig* best = NULL;
    size_t len = 0;

    for (size_t i = 0; i < locations.size(); i++) {
        const std::string& loc = locations[i].path;
        if (uri.compare(0, loc.size(), loc) != 0)
            continue;

        bool boundaryOk;
        if (uri.size() == loc.size()) {
            boundaryOk = true;
        } else if (!loc.empty() && loc[loc.size() - 1] == '/') {
            boundaryOk = true;
        } else {
            boundaryOk = (uri[loc.size()] == '/');
        }
        if (!boundaryOk)
            continue;

        if (loc.size() > len) {
            best = &locations[i];
            len = loc.size();
        }
    }
    return (best);
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  LocationConfig  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

bool LocationConfig::methodAllowed(const std::string& method) const {
    std::vector<std::string>::const_iterator it;
    // HEAD is "GET without a body" (RFC 7231 4.3.2): treat it as requiring
    // GET permission so configs don't need HEAD listed explicitly.
    std::string lookup = (method == "HEAD") ? "GET" : method;

    for (it = allow_methods.begin(); it != allow_methods.end(); it++) {
        if (*it == lookup)
            return (true);
    }
    return (false);

}
