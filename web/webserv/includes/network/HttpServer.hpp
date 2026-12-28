#ifndef HTTPSERVER_HPP
#define HTTPSERVER_HPP

#include "EpollWrapper.hpp"
#include "SocketManager.hpp"
#include "CgiSessionManager.hpp"
#include "ClientConnectionHandler.hpp"
#include "../config/ConfigFile.hpp"
#include "../routing/FileServer.hpp"
#include "../routing/CgiHandler.hpp"
#include "../routing/ErrorHandler.hpp"
#include <string>
#include <vector>

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 8192
#endif

class HttpServer
{
    private:
        EpollWrapper _epoll;
        SocketManager _socket_manager;
        bool _running;
        std::vector<ServerConfig> _servers;
        ErrorHandler _error_handler;
        FileServer _file_server;
        CgiHandler _cgi_handler;
        CgiSessionManager _cgi_session_manager;
        ClientConnectionHandler _connection_handler;

    public:
        HttpServer();
        ~HttpServer();

        void setServerConfigs(const std::vector<ServerConfig>& servers);
        void addPort(int port, const std::string& host = "0.0.0.0");
        void init();
        void run();
        void stop();

    private:
        HttpServer(const HttpServer& other);
        HttpServer& operator=(const HttpServer& other);
};

#endif
