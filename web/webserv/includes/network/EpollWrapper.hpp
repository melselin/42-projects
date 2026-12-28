#ifndef EPOLLWRAPPER_HPP
#define EPOLLWRAPPER_HPP

#include <unistd.h>
#include <sys/epoll.h>
#include <map>
#include <iostream>
#include <cerrno>
#include <cstring>
# define MAX_EVENTS 1024

class EpollWrapper
{
    private:
        int _epoll_fd;
        
        std::map<int, uint32_t> _fd_events;

        EpollWrapper(const EpollWrapper& other);
        EpollWrapper& operator=(const EpollWrapper& other);

    public:
        EpollWrapper();
        ~EpollWrapper();

        void create();
        void addFd(int fd, uint32_t events);
        void modifyFd(int fd, uint32_t events);
        void removeFd(int fd);
        int wait(struct epoll_event* events, int max_events, int timeout = -1);
        void close();
        bool isValid() const;
};

#endif
