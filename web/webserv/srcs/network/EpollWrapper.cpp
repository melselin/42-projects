#include "../../includes/network/EpollWrapper.hpp"

// ----------------------------------------------------------------------------
// CONSTRUCTOR / DESTRUCTOR
// ----------------------------------------------------------------------------

// Constructor initializes epoll_fd to -1 (invalid state)
// The epoll instance is not created yet - create() must be called separately
EpollWrapper::EpollWrapper() : _epoll_fd(-1) {}

// Destructor cleans up the epoll instance if it exists
EpollWrapper::~EpollWrapper() {
    if (_epoll_fd != -1) {
        close();
    }
}

// ----------------------------------------------------------------------------
// ~CORE OPERATIONS
// ----------------------------------------------------------------------------

// Creates a new epoll instance using epoll_create(), matching the subject's
// literal wording ("epoll_create"). The 'size' argument is ignored by the
// kernel since Linux 2.6.8 but must be > 0, so we pass 1.
// After successful creation, the epoll instance is ready to use
// Throws: runtime_error on failure
void EpollWrapper::create() {
    _epoll_fd = epoll_create(1);
    if (_epoll_fd < 0) {
        throw std::runtime_error("Epoll create failed: " + std::string(strerror(errno)));
    }
}

// Adds a file descriptor to the epoll instance
// 
// Common events:
//   EPOLLIN  - Data is available to read
//   EPOLLOUT - Socket is ready to write
//   EPOLLET  - Edge-triggered mode (vs Level-triggered)
//   EPOLLERR - Error occurred on the fd
//   EPOLLHUP - Hang up (connection closed)
//
// The fd_events map stores the events for debugging purposes
// Throws: runtime_error on failure
void EpollWrapper::addFd(int fd, uint32_t events) {
    struct epoll_event ev;
    ev.events = events;
    ev.data.fd = fd;
    
    if (epoll_ctl(_epoll_fd, EPOLL_CTL_ADD, fd, &ev) < 0) {
        throw std::runtime_error("Epoll add fd failed: " + std::string(strerror(errno)));
    }
    _fd_events[fd] = events;
}

// Modifies the events for an existing file descriptor
// Use EPOLL_CTL_MOD operation to change which events to monitor
// Useful when switching from read-only to read-write mode
// Does NOT throw on failure (e.g. EBADF): by the time a caller wants to
// flip a fd's events, that fd may already have been closed by another part
// of the code (same race removeFd() already accounts for below - see its
// comment). Letting that propagate as an exception here used to escape
// HttpServer::run() uncaught and take the whole server down over one
// client's stale fd, so we only warn now, exactly like removeFd().
void EpollWrapper::modifyFd(int fd, uint32_t events) {
    struct epoll_event ev;
    ev.events = events;
    ev.data.fd = fd;
    
    if (epoll_ctl(_epoll_fd, EPOLL_CTL_MOD, fd, &ev) < 0) {
        std::cerr << "Warning: Epoll modify fd failed: " << strerror(errno) << std::endl;
        return;
    }
    _fd_events[fd] = events;  // Update stored events
}

// Removes a file descriptor from the epoll instance
// This is called when a connection is closed
// The fd might already be closed, so we only warn (not throw) on error
// Important! Why not throw? Because fd might have been closed by another part of the code
// And we don't want to crash the server just because of a stale fd
void EpollWrapper::removeFd(int fd) {
    if (epoll_ctl(_epoll_fd, EPOLL_CTL_DEL, fd, NULL) < 0) {
        // Warning if the fd already is closed
        std::cerr << "Warning: Epoll remove fd failed: " << strerror(errno) << std::endl;
    }
    _fd_events.erase(fd);
}

// Waits for I/O events - the core of the event loop
// 
// This function blocks until:
//   - At least one file descriptor is ready for I/O
//   - The timeout expires (if timeout >= 0)
//   - A signal interrupts the call (EINTR)
// 
// param events     - Output array to fill with ready fds
// param max_events - Maximum number of events to return
// param timeout    - -1 = wait forever, 0 = return immediately, >0 = milliseconds
// return Number of ready file descriptors (0 if timeout, >0 if events)
// 
// Edge-triggered (EPOLLET) vs Level-triggered (default):
//   - Level-triggered: epoll_wait returns as long as data is available
//   - Edge-triggered:  epoll_wait returns only once after new data arrives
//                      Must read until EAGAIN/EWOULDBLOCK
// Throws: runtime_error on failure (except EINTR which is handled)
int EpollWrapper::wait(struct epoll_event* events, int max_events, int timeout) {
    int nfds = epoll_wait(_epoll_fd, events, max_events, timeout);
    
    // EINTR means the system call was interrupted by a signal
    // This is not an error - we just continue waiting
    if (nfds < 0 && errno != EINTR) {
        throw std::runtime_error("Epoll wait failed: " + std::string(strerror(errno)));
    }
    return nfds;
}

// ----------------------------------------------------------------------------
// ~CLEANUP & UTILITIES
// ----------------------------------------------------------------------------

// Manually closes the epoll instance
// This is called by the destructor, but can also be called explicitly
// After close, isValid() will return false
// ::close() with the scope resolution operator ensures we call the global
// close() function (not a class method with the same name)
void EpollWrapper::close() {
    if (_epoll_fd != -1) {
        ::close(_epoll_fd);
        _epoll_fd = -1;
    }
    _fd_events.clear();
}

// Checks if the epoll instance is currently open and valid
// returns true if create() was called and epoll is still open
// This is useful before calling epoll_wait to ensure the instance exists
bool EpollWrapper::isValid() const {
    return _epoll_fd != -1;
}
