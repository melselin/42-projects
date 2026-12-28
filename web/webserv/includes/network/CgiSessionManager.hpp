#ifndef CGISESSIONMANAGER_HPP
#define CGISESSIONMANAGER_HPP

#include <map>
#include <string>
#include <vector>
#include <ctime>
#include <sys/types.h>

#include "EpollWrapper.hpp"
#include "SocketManager.hpp"
#include "../config/ConfigFile.hpp"
#include "../http/request.hpp"
#include "../http/response.hpp"
#include "../routing/CgiHandler.hpp"
#include "../routing/ErrorHandler.hpp"

#ifndef BUFFER_SIZE
# define BUFFER_SIZE 8192
#endif


class CgiSessionManager
{
    private:
        struct CgiJob {
            Request request;
            ServerConfig serverConfig;
            LocationConfig locationConfig;
            std::string interpreterPath;
            std::string scriptPath;
            std::string stdinBuffer;
            size_t stdinOffset;
            std::string stdoutBuffer;
            bool reaped;
            bool failed;  
            time_t startTime;
            int stdinFd;
            int stdoutFd;
            pid_t pid;
            bool stdinClosed;
            bool stdoutClosed;

            CgiJob()
                : stdinOffset(0),
                  reaped(false),
                  failed(false),
                  stdinFd(-1),
                  stdoutFd(-1),
                  pid(-1),
                  stdinClosed(false),
                  stdoutClosed(false) {
            }
        };

        EpollWrapper& _epoll;
        SocketManager& _socket_manager;
        ErrorHandler& _error_handler;
        CgiHandler& _cgi_handler;

        std::map<int, CgiJob> _cgiJobs;
        std::map<int, int> _cgiFdToClient;

        Response _buildCgiResponse(const CgiJob& job) const;

        CgiSessionManager(const CgiSessionManager& other);
        CgiSessionManager& operator=(const CgiSessionManager& other);

    public:
        CgiSessionManager(EpollWrapper& epoll, SocketManager& socketManager,
                          ErrorHandler& errorHandler, CgiHandler& cgiHandler);
        ~CgiSessionManager();

        static void installSignalHandler();
        bool isCgiRequest(const Request& req, const ServerConfig& scfg,
                          const LocationConfig*& loc) const;
        bool ownsFd(int fd) const;
        std::string start(const Request& req, const ServerConfig& scfg,
                          const LocationConfig& loc, int client_fd);
        bool hasJobFor(int client_fd) const;
        int handlePipeEvent(int fd, uint32_t events);
        std::vector<int> reapChildren();
        std::vector<int> checkTimeouts();
        void cleanupJob(int client_fd);
        void cleanupAll();

        static bool consumeChildExitedFlag();
};

#endif
