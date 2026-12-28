#ifndef CLIENTCONNECTIONHANDLER_HPP
#define CLIENTCONNECTIONHANDLER_HPP

#include <string>
#include <vector>

#include "EpollWrapper.hpp"
#include "SocketManager.hpp"
#include "CgiSessionManager.hpp"
#include "../config/ConfigFile.hpp"
#include "../http/request.hpp"
#include "../http/SessionManager.hpp"
#include "../routing/ErrorHandler.hpp"

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 8192
#endif

class ClientConnectionHandler
{
    private:
        EpollWrapper& _epoll;
        SocketManager& _socket_manager;
        ErrorHandler& _error_handler;
        CgiSessionManager& _cgi_session_manager;
        const std::vector<ServerConfig>& _servers;
        SessionManager _session_manager;

        std::string _handleHttpRequest(const std::string& request, int client_fd);
        const ServerConfig& _matchServerConfig(int client_fd, const Request& req) const;
        void _applyConnectionHeader(Response& res, const Request& req, int client_fd);
        void _drainClientBuffer(int client_fd);

        bool _isSessionDemoRequest(const std::string& url) const;
        Response _handleSessionDemo(const Request& req, const std::string& sessionId, bool isNewSession);

        ClientConnectionHandler(const ClientConnectionHandler& other);
        ClientConnectionHandler& operator=(const ClientConnectionHandler& other);

    public:
        ClientConnectionHandler(EpollWrapper& epoll, SocketManager& socketManager,
                                ErrorHandler& errorHandler, CgiSessionManager& cgiSessionManager,
                                const std::vector<ServerConfig>& servers);
        ~ClientConnectionHandler();

        void handleClientData(int client_fd);
        void resumePipelinedRequests(int client_fd);
        void handleClientWrite(int client_fd);
        void handleClientError(int client_fd);
};

#endif
