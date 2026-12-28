#include "config/ConfigFile.hpp"
#include "network/HttpServer.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <map>

int main(int argc, char **argv) {
    try {
        std::string configPath = "config/default.config";
        if (argc < 2) {
            std::cout << "Using default config file: " << configPath << std::endl;
        } else if (argc == 2) {
            configPath = argv[1];
            std::cout << "Using config file: " << configPath << std::endl;
        } else {
            std::cerr << "Usage: ./webserv [config_file]" << std::endl;
            return 1;
        }

        ConfigFile config(configPath);
        const std::vector<ServerConfig>& servers = config.getServers();
        std::cout << "Parsed " << servers.size() << " server blocks." << std::endl;

        HttpServer server;
        server.setServerConfigs(servers);

        std::map<std::string, size_t> boundEndpoints;

        for (size_t i = 0; i < servers.size(); i++) {
            std::ostringstream endpoint;
            endpoint << servers[i].host << ":" << servers[i].port;

            std::map<std::string, size_t>::const_iterator existing =
                boundEndpoints.find(endpoint.str());
            if (existing != boundEndpoints.end()) {
                std::ostringstream oss;
                oss << "Fatal error: duplicate 'listen " << servers[i].port
                    << "' on host " << servers[i].host << " in server block "
                    << (i + 1) << " (already declared in server block "
                    << (existing->second + 1) << ").";
                throw std::runtime_error(oss.str());
            }
            boundEndpoints[endpoint.str()] = i;
        }

        for (size_t i = 0; i < servers.size(); i++) {
            std::cout << "Adding server " << i + 1 << " on "
                      << servers[i].host << ":" << servers[i].port << std::endl;
            server.addPort(servers[i].port, servers[i].host);
        }

        server.init();
        server.run();

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
