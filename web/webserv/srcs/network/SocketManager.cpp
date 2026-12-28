#include "../../includes/network/SocketManager.hpp"

SocketManager::SocketManager() {}

SocketManager::~SocketManager() {
    closeAllConnections();
}

// ----------------------------------------------------------------------------
// ~HELPERS
// ----------------------------------------------------------------------------

// Creates a new TCP socket
// Returns: socket file descriptor
// Throws: runtime_error on failure
int SocketManager::_createSocket() {
    int socketFd = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFd < 0) {
        throw std::runtime_error("Socket creation failed: " + std::string(strerror(errno)));
    }
    return socketFd;
}

// Sets a file descriptor to non-blocking mode
// IMPORTANT: This is required for epoll to work properly!
// Throws: runtime_error on failure
void SocketManager::_setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) {
        throw std::runtime_error("Fcntl F_GETFL failed: " + std::string(strerror(errno)));
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0) {
        throw std::runtime_error("Fcntl F_SETFL failed: " + std::string(strerror(errno)));
    }
}

// Sets SO_REUSEADDR option on socket
// Allows immediate reuse of the port after server restart
// Throws: runtime_error on failure
void SocketManager::_setSocketOptions(int fd) {
    int opt = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        throw std::runtime_error("Setsockopt failed: " + std::string(strerror(errno)));
    }
}

// Binds socket to specific IP address and port
// Uses getaddrinfo()/freeaddrinfo() (both explicitly authorized by the
// subject) to turn the configured host string into a sockaddr_in
// AI_NUMERICHOST tells getaddrinfo the host is already a dotted-decimal
// address (or "0.0.0.0"/"*"), so it does a pure syntax parse - no actual
// DNS/network resolution ever happens here.
// Throws: runtime_error on invalid host or bind failure
void SocketManager::_bindSocket(int socketFd, int port, const std::string& host) {
    struct addrinfo hints;
    std::memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_NUMERICHOST | AI_NUMERICSERV;

    std::ostringstream portStr;
    portStr << port;

    struct addrinfo* res = NULL;
    int gaiStatus = getaddrinfo(host.c_str(), portStr.str().c_str(), &hints, &res);
    if (gaiStatus != 0) {
        throw std::runtime_error("Invalid host address: " + host + " (" +
                                  std::string(gai_strerror(gaiStatus)) + ")");
    }

    struct sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    std::memcpy(&addr, res->ai_addr, res->ai_addrlen);
    freeaddrinfo(res);

    if (bind(socketFd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        std::ostringstream oss;
        oss << "Bind failed for port " << port << ": " << strerror(errno);
        throw std::runtime_error(oss.str());
    }
}

// ----------------------------------------------------------------------------
// ~SOCKET MAANGEMENT
// ----------------------------------------------------------------------------

// Creates and configures a new server listening socket
// Steps: create -> set options -> bind -> set non-blocking -> listen
// Throws: runtime_error on any failure
void SocketManager::addServerSocket(int port, const std::string& host) {
    ServerSocket server;
    server.fd = _createSocket();
    server.port = port;
    server.host = host;
    
    _setSocketOptions(server.fd);
    _bindSocket(server.fd, port, host);
    _setNonBlocking(server.fd);
    
    if (listen(server.fd, SOMAXCONN) < 0) {
        close(server.fd);
        throw std::runtime_error("Listen failed: " + std::string(strerror(errno)));
    }
    
    _serverSockets.push_back(server);
    std::cout << "Server socket created on " << host << ":" << port 
              << " (fd: " << server.fd << ")" << std::endl;
}

// Formats an IPv4 address as dotted-decimal text ("a.b.c.d") for logging.
// Replaces inet_ntoa(), which is not on the subject's authorized-function
// list; ntohl() is, so the address is unpacked into its four octets by hand.
std::string SocketManager::_ipToString(struct in_addr addr) {
    uint32_t hostOrder = ntohl(addr.s_addr);
    std::ostringstream oss;
    oss << ((hostOrder >> 24) & 0xFF) << "."
        << ((hostOrder >> 16) & 0xFF) << "."
        << ((hostOrder >> 8) & 0xFF) << "."
        << (hostOrder & 0xFF);
    return oss.str();
}

// Accepts all pending connections on a server socket (non-blocking)
// Returns: vector of new client file descriptors
// Note: Loop continues until no more connections are pending (EAGAIN)
std::vector<int> SocketManager::acceptNewConnection(int serverFd) {
    std::vector<int> newFds;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    
    while (true) {
        int clientFd = accept(serverFd, (struct sockaddr*)&client_addr, &client_len);
        if (clientFd < 0) {
            // No more pending connections
            if (errno != EAGAIN && errno != EWOULDBLOCK) {
                std::cerr << "Accept failed: " << strerror(errno) << std::endl;
            }
            break;
        }

        _setNonBlocking(clientFd);
        // store client addr for logging and lifecycle
        _clientAddrs[clientFd] = client_addr;
        newFds.push_back(clientFd);
        std::cout << "New client connected (fd: " << clientFd
                  << ") from " << _ipToString(client_addr.sin_addr)
                  << ":" << ntohs(client_addr.sin_port) << std::endl;
    }
    return newFds;
}

// ----------------------------------------------------------------------------
// ~CLIENT I/O OPERATIONS
// ----------------------------------------------------------------------------

// Reads data from client socket. Only called after epoll reports the fd
// readable, so the read never blocks.
// Returns: number of bytes read, 0 if connection closed, -1 on error
// (caller closes the connection on <0; errno is never inspected)
ssize_t SocketManager::readFromClient(int clientFd, char* buffer, size_t bufferSize) {
    ssize_t n = recv(clientFd, buffer, bufferSize, 0);
    return n;
}

// Writes data to client socket. Only called after epoll reports the fd
// writable, so the write never blocks.
// Returns: number of bytes written, -1 on error
// (caller closes the connection on <0; errno is never inspected)
ssize_t SocketManager::writeToClient(int clientFd, const char* data, size_t dataSize) {
    // MSG_NOSIGNAL avoids SIGPIPE if the peer closed its side first
    ssize_t n = send(clientFd, data, dataSize, MSG_NOSIGNAL);
    return n;
}

// ----------------------------------------------------------------------------
// ~CONNECTION MANAGEMENT
// ----------------------------------------------------------------------------

// Closes a single connection and cleans up associated buffers
void SocketManager::closeConnection(int fd) {
    std::cout << "Closing connection on fd " << fd;
    std::map<int, struct sockaddr_in>::iterator itAddr = _clientAddrs.find(fd);
    if (itAddr != _clientAddrs.end()) {
        std::cout << " (peer=" << _ipToString(itAddr->second.sin_addr) << ":" << ntohs(itAddr->second.sin_port) << ")";
    }
    std::cout << std::endl;
    ::close(fd);
    _clientBuffers.erase(fd);
    _responseBuffers.erase(fd);
    _clientAddrs.erase(fd);
    clearCloseAfterWrite(fd);
    clearContinueSent(fd);
}

// Closes ALL connections (both server and client sockets) + is used during shutdown
void SocketManager::closeAllConnections() {
    // Close all server sockets
    for (size_t i = 0; i < _serverSockets.size(); ++i) {
        if (_serverSockets[i].fd != -1) {
            ::close(_serverSockets[i].fd);
        }
    }
    _serverSockets.clear();
    
    // Close all client sockets
    for (std::map<int, std::string>::iterator it = _clientBuffers.begin();
         it != _clientBuffers.end(); ++it) {
        ::close(it->first);
    }
    _clientBuffers.clear();
    _responseBuffers.clear();
}

// ----------------------------------------------------------------------------
// ~GETTER
// ----------------------------------------------------------------------------

const std::vector<ServerSocket>& SocketManager::getServerSockets() const {
    return _serverSockets;
}

const std::map<int, std::string>& SocketManager::getClientBuffers() const {
    return _clientBuffers;
}

std::map<int, std::string>& SocketManager::getClientBuffers() {
    return _clientBuffers;
}

const std::map<int, std::string>& SocketManager::getResponseBuffers() const {
    return _responseBuffers;
}

std::map<int, std::string>& SocketManager::getResponseBuffers() {
    return _responseBuffers;
}

// ----------------------------------------------------------------------------
// ~BUFFER MANAGEMENT
// ----------------------------------------------------------------------------

// Replace entire client buffer with new data
void SocketManager::setClientBuffer(int fd, const std::string& data) {
    _clientBuffers[fd] = data;
}

// Append data to existing client buffer (for partial reads)
void SocketManager::appendToClientBuffer(int fd, const std::string& data) {
    _clientBuffers[fd] += data;
}

// Clear client buffer (after request is fully received)
void SocketManager::clearClientBuffer(int fd) {
    _clientBuffers[fd].clear();
}

// Set response buffer to be sent to client
void SocketManager::setResponseBuffer(int fd, const std::string& response) {
    _responseBuffers[fd] = response;
}

// Clear response buffer after sending
void SocketManager::clearResponseBuffer(int fd) {
    _responseBuffers[fd].clear();
}

void SocketManager::appendResponseBuffer(int fd, const std::string& response) {
    _responseBuffers[fd] += response;
}

void SocketManager::setCloseAfterWrite(int fd, bool close) {
    if (close) {
        // Once marked to close, don't allow override to keep-alive
        _closeAfterWrite[fd] = true;
    } else {
        // Only set to false if not already marked for close
        std::map<int, bool>::iterator it = _closeAfterWrite.find(fd);
        if (it == _closeAfterWrite.end()) {
            _closeAfterWrite[fd] = false;
        }
        // If already marked for close, do not override
    }
}

bool SocketManager::shouldCloseAfterWrite(int fd) const {
    std::map<int, bool>::const_iterator it = _closeAfterWrite.find(fd);
    if (it == _closeAfterWrite.end())
        return true; // default to close for safety
    return it->second;
}

void SocketManager::clearCloseAfterWrite(int fd) {
    _closeAfterWrite.erase(fd);
}

bool SocketManager::hasSentContinue(int fd) const {
    std::map<int, bool>::const_iterator it = _continueSent.find(fd);
    return it != _continueSent.end() && it->second;
}

void SocketManager::markContinueSent(int fd) {
    _continueSent[fd] = true;
}

void SocketManager::clearContinueSent(int fd) {
    _continueSent.erase(fd);
}

// ----------------------------------------------------------------------------
// ~UTILITIES
// ----------------------------------------------------------------------------

// Checks if a file descriptor belongs to a server socket
// Used in epoll loop to distinguish server vs client sockets
bool SocketManager::isServerSocket(int fd) const {
    for (size_t i = 0; i < _serverSockets.size(); ++i) {
        if (_serverSockets[i].fd == fd) {
            return true;
        }
    }
    return false;
}

bool SocketManager::isTrackedClient(int fd) const {
    return _clientAddrs.find(fd) != _clientAddrs.end();
}
