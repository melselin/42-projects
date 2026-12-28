#include "../../includes/network/HttpServer.hpp"

#include <cerrno>
#include <cstring>
#include <iostream>

// ----------------------------------------------------------------------------
// ~CONSTRUCTOR / DESTRUCTOR
// ----------------------------------------------------------------------------

HttpServer::HttpServer()
    : _running(false),
      _file_server(_error_handler),
      _cgi_session_manager(_epoll, _socket_manager, _error_handler, _cgi_handler),
      _connection_handler(_epoll, _socket_manager, _error_handler, _cgi_session_manager, _servers) {
}

HttpServer::~HttpServer() {
    stop();
}

// ----------------------------------------------------------------------------
// ~CONFIGURATION
// ----------------------------------------------------------------------------

// Sets the server configurations for virtual hosting
// Parameters: servers - Vector of ServerConfig objects containing server settings
void HttpServer::setServerConfigs(const std::vector<ServerConfig>& servers) {
    _servers = servers;
}

// Adds a listening port for the server
// Parameters: port - The port number to listen on, host - The host/interface address to bind to
void HttpServer::addPort(int port, const std::string& host) {
    _socket_manager.addServerSocket(port, host);
}

// ----------------------------------------------------------------------------
// ~INITIALIZATION
// ----------------------------------------------------------------------------

// Initializes the server by creating epoll instance and adding server sockets
// Throws: May throw exceptions from epoll creation or socket operations
void HttpServer::init() {
    _epoll.create();

    CgiSessionManager::installSignalHandler();

    const std::vector<ServerSocket>& servers = _socket_manager.getServerSockets();
    for (size_t i = 0; i < servers.size(); ++i) {
        _epoll.addFd(servers[i].fd, EPOLLIN);
    }

    _running = true;
    std::cout << "HTTP Server initialized with " << servers.size() << " ports" << std::endl;
}

// ----------------------------------------------------------------------------
// ~MAIN SERVER LOOP
// ----------------------------------------------------------------------------

// Main server loop - accepts connections and processes events
void HttpServer::run() {
    if (!_epoll.isValid()) {
        throw std::runtime_error("Epoll not initialized. Call init() first.");
    }

    struct epoll_event events[MAX_EVENTS];

    std::cout << "HTTP Server is running..." << std::endl;

    while (_running) {
        int nfds = _epoll.wait(events, MAX_EVENTS, 1000);

        if (nfds < 0) {
            if (errno != EINTR) {
                std::cerr << "Epoll wait error" << std::endl;
                break;
            }
            nfds = 0;
        }

        for (int i = 0; i < nfds; ++i) {
            int fd = events[i].data.fd;

            if (_cgi_session_manager.ownsFd(fd)) {
                int finishedClient = _cgi_session_manager.handlePipeEvent(fd, events[i].events);
                if (finishedClient != -1 && _socket_manager.isTrackedClient(finishedClient)) {
                    _connection_handler.resumePipelinedRequests(finishedClient);
                }
                continue;
            }

            if (_socket_manager.isServerSocket(fd)) {
                std::vector<int> new_fds = _socket_manager.acceptNewConnection(fd);
                for (size_t j = 0; j < new_fds.size(); ++j) {
                    _epoll.addFd(new_fds[j], EPOLLIN);
                }
            } else {
                if (!_socket_manager.isTrackedClient(fd)) {
                    continue;
                }
                if (events[i].events & EPOLLIN) {
                    _connection_handler.handleClientData(fd);
                }
                if (events[i].events & EPOLLOUT) {
                    _connection_handler.handleClientWrite(fd);
                }
                if (events[i].events & (EPOLLERR | EPOLLHUP)) {
                    _connection_handler.handleClientError(fd);
                }
            }
        }

        // Check for CGI timeouts (5 seconds)
        std::vector<int> timedOut = _cgi_session_manager.checkTimeouts();
        for (size_t i = 0; i < timedOut.size(); ++i) {
            if (_socket_manager.isTrackedClient(timedOut[i])) {
                _connection_handler.resumePipelinedRequests(timedOut[i]);
            }
        }

        if (CgiSessionManager::consumeChildExitedFlag()) {
            std::vector<int> reaped = _cgi_session_manager.reapChildren();
            for (size_t i = 0; i < reaped.size(); ++i) {
                if (_socket_manager.isTrackedClient(reaped[i])) {
                    _connection_handler.resumePipelinedRequests(reaped[i]);
                }
            }
        }
    }
}

// ----------------------------------------------------------------------------
// ~SHUTDOWN
// ----------------------------------------------------------------------------

// Stops the server and cleans up all resources
void HttpServer::stop() {
    _running = false;
    _cgi_session_manager.cleanupAll();
    _socket_manager.closeAllConnections();
    _epoll.close();
    std::cout << "HTTP Server stopped" << std::endl;
}
