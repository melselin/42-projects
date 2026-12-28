#ifndef SOCKETMANAGER_HPP
#define SOCKETMANAGER_HPP

#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <iostream>
#include <fcntl.h>
#include <string>
#include <vector>
#include <map>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sstream> 

struct ServerSocket {
	int fd;
	int port;
	std::string host;
	struct sockaddr_in address;
};

class SocketManager {
private:
//Container for all server sockets
	std::vector<ServerSocket> _serverSockets;
    
//Buffer for incoming data from clients *key: client fd, value: data*
	std::map<int, std::string> _clientBuffers;
// Store client sockaddr for better logging
	std::map<int, struct sockaddr_in> _clientAddrs;
    
//Buffer for outgoing responses to clients *key: client fd, value: response*
	std::map<int, std::string> _responseBuffers;
	std::map<int, bool> _closeAfterWrite;
	std::map<int, bool> _continueSent;
    
//Helpers
	int _createSocket();
	void _setNonBlocking(int fd);
	void _setSocketOptions(int fd);
	void _bindSocket(int socketFd, int port, const std::string& host);
	static std::string _ipToString(struct in_addr addr);
    
public:
	SocketManager();
	~SocketManager();
    
//Socket management
	void addServerSocket(int port, const std::string& host);
	std::vector<int> acceptNewConnection(int serverFd);
   
//Getters
	const std::vector<ServerSocket>& getServerSockets() const;
	const std::map<int, std::string>& getClientBuffers() const;
	std::map<int, std::string>& getClientBuffers(); 
	const std::map<int, std::string>& getResponseBuffers() const;
	std::map<int, std::string>& getResponseBuffers();   
    
//Client I/O operations
	ssize_t readFromClient(int clientFd, char* buffer, size_t bufferSize);
	ssize_t writeToClient(int clientFd, const char* data, size_t dataSize);

    
//Buffer management for client data
	void setClientBuffer(int fd, const std::string& data);
	void setResponseBuffer(int fd, const std::string& response);
	void appendToClientBuffer(int fd, const std::string& data);
	void clearClientBuffer(int fd);
	void clearResponseBuffer(int fd);
	void appendResponseBuffer(int fd, const std::string& response);

// Connection close-after-write control
	void setCloseAfterWrite(int fd, bool close);
	bool shouldCloseAfterWrite(int fd) const;
	void clearCloseAfterWrite(int fd);

// "100 Continue" tracking (see _continueSent above)
	bool hasSentContinue(int fd) const;
	void markContinueSent(int fd);
	void clearContinueSent(int fd);

//Connection management
	void closeConnection(int fd);
	void closeAllConnections();

// Utility
	bool isServerSocket(int fd) const;
	bool isTrackedClient(int fd) const;
};

#endif
