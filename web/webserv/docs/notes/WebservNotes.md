# Building an HTTP web server

## Project Description

### General rules

- Program must be written in c++ 98  
- Program must not crash or terminate unexpectedly
- Makefile must compile resource files and must not relink
- Makefile must contain $(NAME), all, clean, fclean, re
- Code must compile with c++, -Wall -Wextra -Werror flags, and c++98
- Program must take config file as argument

### Requirements

[] Program must use a configuration file, either provided as argument or available in a default path  
[] Cannot execve to another web server  
[] Server must remain non-blocking at all times  
[] Server must properly handle client disconnections  
[] Can only use one poll() for all the I/O operations between the clients and the server (listen included)  
[] poll() must monitor both reading and writing simultaneously  
[] Must never do a read or write operation without going through poll()  
[] Checking the value of errno to adjust the server behaviour is strictly forbidden after performing a read or write operation  
[] Not required to use poll() for regular disk files, read and write on them do not require readiness notifications  
➠ I/O that can wait for data must be non-blocking and driven by a single poll(), calling read or write on them without prior readiness will result in a 0 grade  
[] When using poll(), can use every associated macro or helper function  
[] A request to the server should never hang indefinitely  
[] Server must be compatible with standard web browsers of your choice  
[] Nginx may be used to compare headers and answer behaviours  
[] HTTP response status code must be accurate  
[] Server must have a default error page if none are provided  
[] Can't use fork or anything other than CGI  
[] Must be able to serve a fully static website  
[] Clients must be able to upload files  
[] Need at least the GET, POST, DELETE methods  
[] Stress test the server to make sure it remains available at all times  
[] Server must be able to listen to multiple ports to deliver different content  

### Configuration file

See server section of the NGINX configuration file

You should be able to:
[] Define all the interface:port pairs on which your server will listen to (defining multiple websites served by your program)
[] Set up default error pages
[] Set the maximum allowed size for client request bodies
[] Specify rules or configurations on a URL/route (no regex required) for a website among the following:
	- List of accepted HTTP methods for the route
	- HTTP redirection
	- Directory where the requested file should be located
	- Enabling or disabling directory listing
	- Default file to serve when the requested resource is a directory
	- Uploading files from the clients to the server is authorized, and storage location is provided
	- Execution of CGI, based on file extension 

Config files and default files must be provided to test and demonstrate that every feature works during the evaluation

There can be other rules or configuration information in the configuration file

#### CGI

- Full request and arguments provided by the client must be available to the CGI
- For chunked requests, your server needs to un-chunk them, the CGI will expect EOF as the end of the body
- Same applies to the output of the CGI. If no content_length is returned from the CGI, EOF will mark the end of the returned data
- CGI should be run in the correct directory for relative path file access
- Server should support at least one CGI

➠ Write tests in a more suitable language (python, golang, c or even c++)

### Bonus part

Additional features that can be implemented
- support cookies and session management
- handle multiple CGI types

## Resources

### [Creating HTTP server from scratch - Medium blogpost](https://medium.com/@sakhawy/creating-an-http-server-from-scratch-ed41ef83314b)  
**Network socket**  
| Server socket       | Client socket |  
| ------------------- | --------------|
| 1. bind()           |               |
| 2. listen()         |               |
| 3. accept()         | 4. connect()  |
|                     | 5. send()     |
| 6. recv()           |               |
| 7. send()           | 8. recv()     |
| 9. conn.close()     |               |

**HTTP Messages**  
Request
- request line (method, request target, http version) CRLF
- optional headers CRLF
- CRLF
- optional data  

Response
- status line CRLF
- optional headers CRLF
- CRLF
- optional data


CRLF: carriage return line feed (\r\n)  
HTTP stands for Hypertext Transfer Protocol

### [Developer Mozilla](https://developer.mozilla.org/en-US/docs/Web/HTTP/Guides/Overview)

[Webserve 42 Project](https://m4nnb3ll.medium.com/webserv-building-a-non-blocking-web-server-in-c-98-a-42-project-04c7365e4ec7)

### [RFC HTTP 1.0](https://datatracker.ietf.org/doc/html/rfc1945)
See [RFCNotes.md](RFCNotes.md)

[Nginx Config File Guide](https://nginx.org/en/docs/beginners_guide.html#conf_structure)

[Webserv Nginx-like server in c++](https://www.alimnaqvi.com/blog/webserv#config-file)

TLS
TCP
user agent

