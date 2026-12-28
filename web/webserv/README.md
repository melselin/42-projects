*This project has been created as part of the 42 curriculum by alonsanc, lakkerma, and mwelfrin.*  

# 🌐 Webserv

> *A custom HTTP/1.1 web server developed in C++98 as part of the 42 curriculum*

<div align="center">

![42 Project](https://img.shields.io/badge/42-Webserv-000000?style=for-the-badge&logo=42&logoColor=white)
![C++](https://img.shields.io/badge/C++-98-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Linux](https://img.shields.io/badge/Linux-Compatible-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen?style=for-the-badge)

</div>

---

## 📋 Table of Contents

- [Description](#-description)
- [Instructions](#-instructions)
- [Resources](#resources)
- [Authors](#-authors)

---

## 📖 Description

**Webserv** is a custom HTTP/1.1 web server developed from scratch in **C++98**. The project aims to provide a deep understanding of how real web servers work by implementing core components manually, without relying on external libraries.

### Key Concepts Implemented

- 🔌 **Socket Management** - Low-level POSIX socket programming
- 📨 **HTTP Request Parsing** - Manual parsing of HTTP/1.1 requests
- 🧭 **Routing** - Dynamic and static route handling
- 📤 **Response Generation** - Building valid HTTP responses
- ⚙️ **CGI Execution** - Running external programs via CGI
- 📝 **Configuration Parsing** - Nginx-inspired configuration files

Unlike production servers such as Nginx or Apache, every major component is manually implemented using POSIX system calls and an event-driven architecture based on **epoll**.

---

## ✨ Features

### Core Functionality

| Feature | Status | Description |
|---------|--------|-------------|
| HTTP/1.1 Request Parsing | ✅ | Complete request parsing following RFC standards |
| Event-driven Architecture | ✅ | Non-blocking I/O with epoll |
| Non-blocking Sockets | ✅ | All sockets operate in non-blocking mode |
| Multiple Client Connections | ✅ | Simultaneous connection handling |
| Virtual Server Configuration | ✅ | Multiple server blocks support |
| Nginx-inspired Parser | ✅ | Configuration file parsing |
| HTTP Methods | ✅ | GET, POST, DELETE methods |
| Static File Serving | ✅ | Serving files from document root |
| Request Routing | ✅ | Route matching and handling |
| MIME Type Detection | ✅ | Automatic MIME type detection |
| File Upload Support | ✅ | Handling file uploads via POST |
| CGI Infrastructure | ✅ | CGI execution pipeline (in progress) |
| HTTP Error Handling | ✅ | Comprehensive error responses |
| Redirections | ✅ | 3xx status codes support |
| Configurable Locations | ✅ | Location block configuration |
| Body Size Limitation | ✅ | Configurable max request body size |

### Bonus Features

| Feature | Status | Description |
|---------|--------|-------------|
| Cookies & Session Management | ✅ | In-memory, cookie-based sessions (`session_id`) issued to every client; per-session server-side data store; live demo at `/session-demo`; CGI scripts also receive/return cookies (`HTTP_COOKIE` / `Set-Cookie`) |
| Multiple CGI Types | ✅ | Python and PHP (`php-cgi`) both supported via `cgi_extension` |

See [Cookies & Session Management](#-cookies--session-management-bonus) below for details and how to try it.

### Supported HTTP Features

- **Methods**: GET, POST, DELETE
- **Status Codes**: 200, 201, 204, 301, 302, 303, 307, 308, 400, 403, 404, 405, 413, 500, 501, 502, 503, 504
- **Headers**: Content-Type, Content-Length, Host, Connection, etc.
- **MIME Types**: HTML, CSS, JavaScript, Images, etc.

---

## 📁 Project Structure

```bash
webserv/
├── includes/
│ ├── config/ # Configuration parsing headers
│ ├── http/ # HTTP protocol headers
│ ├── network/ # Networking headers
│ └── routing/ # Routing and request handling headers
│
├── srcs/
│ ├── config/ # Configuration implementation
│ ├── http/ # HTTP implementation (request/response, sessions)
│ ├── network/ # Network implementation
│ └── routing/ # Routing implementation
│
├── www/ # Web content directory
├── config/ # Configuration files
├── Makefile # Build system
└── README.md # Project documentation
```
---

## 📋 Instructions

### Prerequisites

- 🐧 **Linux** operating system
- 📦 **GNU Make**
- 🔧 **g++** compiler with C++98 support

## Compilation


### Compile the project

```bash
make
```
### Clean object files
```bash
make clean
```
### Full clean (objects + executable)
```bash
make fclean
```
### Rebuild from scratch
```bash
make re
```
## Running the Server

### Start with default configuration
```bash
./webserv
```
### Start with custom configuration file
```bash
./webserv config/default.config
```
## Testing

### Open in web browser
```bash
http://localhost:8080
```
### Test with curl
```bash
curl http://localhost:8080/
```
## Technical Overview

### Architecture

The project is organized into four main modules:

#### 1. Configuration Parser
- Parses Nginx-like configuration files
- Validates directives and parameters
- Creates server configuration objects
- Handles virtual host configuration

#### 2. Networking Module
- Socket creation and binding
- Non-blocking socket configuration
- Client connection management
- epoll event loop and multiplexing
- I/O readiness notifications

#### 3. HTTP Module
- Request parsing and validation
- Header processing and normalization
- Body handling with size limits
- Response generation and formatting
- Status code management

#### 4. Routing Module
- Route matching algorithms
- Static file serving
- Directory listing support
- CGI execution integration
- Error handling and custom error pages
- Redirection management

### Event Loop Architecture
```bash
+-----------------------------------------+
| epoll Event Loop |
+-----------------------------------------+
| +-----------------------------------+ |
| | Listening Socket (Server) | |
| +--------------+--------------------+ |
| | |
| +--------------v--------------------+ |
| | Accept New Connections | |
| +--------------+--------------------+ |
| | |
| +--------------v--------------------+ |
| | Client Socket Events | |
| +--------------+--------------------+ |
| | |
| +--------------v--------------------+ |
| | Read/Write Data | |
| +--------------+--------------------+ |
| | |
| +--------------v--------------------+ |
| | Process HTTP Requests | |
| +--------------+--------------------+ |
| | |
| +--------------v--------------------+ |
| | Generate Responses | |
| +-----------------------------------+ |
+-----------------------------------------+
```

---

## 🍪 Cookies & Session Management (Bonus)

webserv implements a minimal, self-contained session layer (C++98, no external
libraries), demonstrating the bonus "cookies and session management" feature.

### How it works

- **One cookie identifies a client.** On any request that doesn't already carry
  a valid `session_id` cookie, the server generates a new opaque session id,
  creates a server-side session record, and returns it via `Set-Cookie`. This
  applies to *every* response - static files, uploads, and routed pages alike
  - so a browser only ever needs to visit the site once to be assigned a
  session.
- **Session data lives entirely server-side** (`SessionManager`, see
  `includes/http/SessionManager.hpp` / `srcs/http/SessionManager.cpp`), keyed
  by the session id. The cookie itself only ever carries the opaque id, never
  actual data - the standard, safer way to do sessions.
- **Sessions expire** after 30 minutes of inactivity and are swept lazily (no
  background thread needed) whenever a session is looked up.
- **CGI scripts get cookies too**: the raw `Cookie` header is forwarded to CGI
  processes as `HTTP_COOKIE` (see `CgiHandler::buildEnv`), and any `Set-Cookie`
  header a CGI script prints is passed straight through to the client - a CGI
  script can run its own, independent cookie/session logic.

### Try it

With the server running (`./webserv config/test.conf`, for example):

```bash
# 1. Built-in session demo - server-side visit counter + name, using webserv's
#    own session_id cookie:
curl -i -c cookies.txt http://127.0.0.1:8080/session-demo
curl -i -c cookies.txt -b cookies.txt "http://127.0.0.1:8080/session-demo?name=Ada"
curl -i -c cookies.txt -b cookies.txt http://127.0.0.1:8080/session-demo   # visit count goes up
curl -i -c cookies.txt -b cookies.txt "http://127.0.0.1:8080/session-demo?reset=1"  # logout

# 2. CGI-level cookie example - a Python CGI script reading/setting its own
#    cookie, independent of the session_id cookie above:
curl -i -c cgi_cookies.txt http://127.0.0.1:8080/cgi-bin/cookie_test.py
curl -i -c cgi_cookies.txt -b cgi_cookies.txt http://127.0.0.1:8080/cgi-bin/cookie_test.py
```

Or just open `http://127.0.0.1:8080/session-demo` in a browser: it's a small
HTML page with a form to set your name and a link to reset the session.

### Limitations (by design, for a school project)

- The session id generator combines time, pid, a counter, and `rand()` - it is
  **not** cryptographically secure and is not meant to protect sensitive data.
- No persistence across server restarts (sessions live in memory only).
- Cookies are not signed/encrypted.

---

## Resources

### HTTP Standards
- RFC 7230 - HTTP/1.1 Message Syntax
  https://tools.ietf.org/html/rfc7230
- RFC 7231 - HTTP/1.1 Semantics and Content
  https://tools.ietf.org/html/rfc7231
- Mozilla Developer Network (MDN)
  https://developer.mozilla.org/

### Linux / POSIX
- socket(2) - https://man7.org/linux/man-pages/man2/socket.2.html
- bind(2) - https://man7.org/linux/man-pages/man2/bind.2.html
- listen(2) - https://man7.org/linux/man-pages/man2/listen.2.html
- accept(2) - https://man7.org/linux/man-pages/man2/accept.2.html
- epoll(7) - https://man7.org/linux/man-pages/man7/epoll.7.html
- fork(2) - https://man7.org/linux/man-pages/man2/fork.2.html
- execve(2) - https://man7.org/linux/man-pages/man2/execve.2.html
- dup2(2) - https://man7.org/linux/man-pages/man2/dup2.2.html
- pipe(2) - https://man7.org/linux/man-pages/man2/pipe.2.html
- waitpid(2) - https://man7.org/linux/man-pages/man2/waitpid.2.html

### C++
- ISO C++98 Standard - https://isocpp.org/
- cppreference.com - https://en.cppreference.com/

### Networking
- Beej's Guide to Network Programming
  https://beej.us/guide/bgnet/

---

### AI Usage

Artificial intelligence tools were used as learning aids during development to:

- Explain HTTP concepts and standards
- Understand networking and CGI mechanisms
- Discuss implementation approaches and design patterns

> **Note**: All implementation choices, architecture decisions, testing, and integration were performed by the project authors. AI was used solely as a supplementary learning tool.

---

## Authors

This project was created as part of the 42 curriculum by:

- **alonsanc** - https://github.com/alonsanc
- **lakkerma** - https://github.com/lakkerma
- **mwelfrin** - https://github.com/mwelfrin

---

<div align="center">

**Made with ❤️, 🩸 and 💧 at 42**

</div>
