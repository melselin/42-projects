# [RFC HTTP 1.0](https://datatracker.ietf.org/doc/html/rfc1945)
- Builds on the discipline of reference provided by URI as a location or name to indicate the resource on which a method is to be applied. Messages are passed in a format similar to internet mail  
- HTTP used as a generic protocol for communication between user agents and proxies/gateways to other internet protocols (Simple Mail Transfer Protocol (SMTP), File Transfer Protocol (FTP)), allowing basic hypermedia access to resources available from different applications  

## Vocabulary: 
- connection: a transport layer virtual circuit established between two application programs for the purpose of communication;
- message: basic unit of HTTP communication, consisting of a structured sequence of octets and transmitted via the connection;
- request: HTTP request message;
- response: HTTP response message;
- resource: network data object or service which can be identified by the URI (uniform resource identifier);
- entity: particular representation or rendition of a data resource, or reply from a service resource, that may be enclosed within a request or response message. Consists of meta-information (entity headers) and content (entity body);
- client: application program that establishes connections for the purpose of sending requests;
- user agent: the client which initiates a request (browsers, editors, spiders, pther end user tools);
- server: application program that accepts connections in order to service requests by sending back responses;
- origin server: server on which a given resource resides or is to be created;
- proxy: intermediary program which acts as both a client and a server for the purpose of making requests on behalf of other clients. Requests are serviced internally or by passing them, with possible translations, to other servers. A proxy must interpret, rewrite if necessary, a request message before forwarding it;
- gateway: a server which acts as an intermediary for another server. Different with proxy, gateway receives requests as if it were the origin server for the requested resource;
- tunnel: an intermediary program which is acting as a blind relay between two connections. Once active, a tunnel is not considered a party to the HTTP connection. It ceases to exist once both ends of the relayed connection are closed -> used when a portal is necessary and the intermediary cannot/should not interpret the relayed communication;
- cache: a program's local store of response messages + the subsystem that controls message storage, retrieval, deletion. A cache stores cachable responses in order to reduce the response time and network bandwith consumption of future, similar requests -> a cache cannot be used by server while it is acting as a tunnel;

Any given program can act both as a client or as a server. These terms refer only to the role performed by a program for a specific connection. Behavior may switch based on the nature of each request.

## Overall Operation
HTTP protocol is based on a request/response paradigm.
- client establishes a connection with a server
- client sends request to the server in the form of a request method, URI, protocol version
- it is followed by MIME-like (Multipurpose Internet Mail Extensions) message contained request modifiers, client information, and body content
- server responds with a status line, including message's protocol version and a success/error code
- followed by MIME-like message containing server information, entity meta-information, and possible body content.  

Most HTTP communication is initiated by a user agent and consists of a request to be applied to a resource on an origin server.  
It can consist of a single connection, or a more complex connection consisting of intermediaries (proxy, gateway, tunnel).  
Some HTTP communication options may only apply to the nearest non-tunnel neighbor, only to the end-points of the chain, or to all connections along the chain.  
Each participant may be engaged in multiple, simultaneous connections.  
Any party to the connection, which is not a tunnel, may employ an internal cache for handling requests. Not all responses are cacheable, and some requests may contain modifiers which place certain requirements on cache behavior.  

HTTP communication generally takes place over TCP/IP (Transmission Control Protocol) connections.  
The default port is 80 but other ports can be used.  
HTTP only presumes a reliable transport, any protocol that can provide such can be used.  
Current practice requires that the connection be established by the client prior to each request, and that it be closed by the server after sending the response.  
Both client and server should be aware that the connection may be interrupted at any time by either party and should handle such closing in a predictable fashion. The closing of the connection by either or both parties always terminates the current request, regardless of its status.  

## Protocol Parameters
### HTTP Version
HTTP uses a `<major>.<minor>` numbering to indicate the version of the protocol.  
The version of an HTTP message is indicated by an HTTP-Version field in the first line of the message.  
`HTTP-Version   = "HTTP" "/" 1*DIGIT "." 1*DIGIT`  
The major and minor number must be treated as separate integers, and each may be incremented higher than a single digit. Leading zeros must be ignored by recipient and never generated by sender.  
If the protocol version is not specified, must assume that it is in HTTP/0.9.  
HTTP/1.0 servers must:
- recognize the format of the request line for versions 1.0 and 0.9 requests;
- understand any valid request for the 1.0 and 0.9 versions;
- respond appropriately with a message in the same protocol version used by the client.  

HTTP/1.0 clients must:
- recognize the format of the status-line for 1.0 responses;
- understand any valid response in the format of 0.9 or 1.0.

### Uniform Resource Identifiers
URIs are simply formatted strings which identify a network resource (WWW addresses, universal document identifiers, URI, combination of universal resource locators and names).  
Can be represented in absolute form or relative to some known base URI. Absolute URIs always begin with a scheme name followed by a colon.  

#### http URL
- used to locate a network via the HTTP protocol
- http_URL = `"http:" "//" host [ ":" port ] [ abs_path ]`
- host = `<A legal internet host domain name or IP address (in dotted decimal form)>`
- port = `*DIGIT`  

If the port is empty or not given, port 80 is assumed.  
The identified resource is located at the server listening for TCP connections on that port of that host, and the request-URI for that resource is abs_path.   
If the abs_path is not present in the URL, it must be given as a "/" when used as a request-URI.  
➠ HTTP protocol is independent from the transport layer protocol but the http URL only identifies resources by their TCP location, thus non-TCP resources must be identified by some other URI scheme.  
The canonical form for "http" URLs is obtained by converting any
   UPALPHA characters in host to their LOALPHA equivalent (hostnames are
   case-insensitive), eliding the [ ":" port ] if the port is 80, and
   replacing an empty abs_path with "/".

### Date/time format
Three format are accepted by HTTP protocol:  
- `Sun, 06 Nov 1994 08:49:37 GMT    ; RFC 822, updated by RFC 1123`
- `Sunday, 06-Nov-94 08:49:37 GMT   ; RFC 850, obsoleted by RFC 1036`
- `Sun Nov  6 08:49:37 1994         ; ANSI C's asctime() format`

First format is preferred but HTTP/1.0 clients and servers that parse the format should accept all three (and be robust in accepting other date format values), but must never generate the third one.  
All HTTP/1.0 date/time stamps must be represented in Universal Time (UT) without exception.

### Character set
HTTP character sets are identified by case-insensitive tokens. The complete set of tokens are defined by the IANA Character Set registry

### Content Coding
Content coding values are used to indicate an encoding transformation that has been applied to a resource.  
Used to allow a document to be compressed or encrypted without losing the identity of its underlying media type.  
Resource is stored in this encoding and only decoded before rendering or analogous usage.  
`content-coding = "x-gzip" | "x-compress" | token`  
All content-coding values are case-insensitive.  
HTTP/1.0 uses content-coding values in the Content-Encoding header field.
- describes content-coding
- indicates which decoding mechanism will be required

A single program may be capable of decoding multiple content-coding formats (x-gzip, x-compress).

### Media Types
HTTP uses Internet Media Types (MTRP) in the content-type header field in order to provide open and stensible data typing:  
`media-type     = type "/" subtype *( ";" parameter )`  
`type           = token`  
`subtype        = token`  
Parameters may follow the type/subtype in the form attribute/value pairs:  
`parameter      = attribute "=" value`  
`attribute      = token`  
`value          = token | quoted-string`  
The type, subtype, and parameter attributes names are case-insensitive.  
Parameter values maybe or may not be case-sensitive, depending on the semantics of the parameter name.  
LWS (leading white spaces) must not be generated between the type and the subtype, nor between an attribute and its value.  
If a media type has an unrecognized parameter, a user agent should treat the media type as if the unrecognized parameter and its value were not present.  
1.0 applications should only use media type parameters when they are necessary to define the content of a message.  
Internet media types are registered with a canonical form. If the body has been encoded, the underlying data should be in canonical form prior to being encoded.  
HTTP applications must accept CRLF, bare CR, and bare LF as being representative of a line break in text media received via HTTP.  
MIME provides for a number of "multipart" types -- encapsulations of
   several entities within a single message's Entity-Body.  
All multipart types share a common syntax and must include a boundary
   parameter as part of the media type value.  
### Product Token
Used to allow communicating applicatiosn to identify themselves via a simple product token, with an optional slash and version designator.  
By convention, the products are listed in order of their significance for identifying the application:  
`product         = token ["/" product-version]`  
`product-version = token`  

## HTTP Message
### Message Types
HTTP messages consist of requests from client to server and responsed from server to client.  
1.0 handles full-request and full-response communication.  
Both messages may include optional header fields and an entity body.  
The entity body is separated from the headers by a null line.  
➠ Simple-request and simple-response do not allow the use of any header information and are limited to a single request method (GET).  

### Message Headers
Header fields include general-header, request-header, response-header, entity-header.  
Each header fields consist of a name followed by a colon, a single space character, and the field value:
`HTTP-header    = field-name ":" [ field-value ] CRLF`  
Order of the headers is not significant but it is good practice to send the general-header fields first, followed by request-header or response-header fields prior to the entity-header fields.  
If multiple headers with the same field-name are present, it should be possible to combine them in one "field-name: field-value" pair, without changing the semantics, by appending each subsequent field-value to the first, each separated by a comma, if the entire field-value is separated by commas.

### General Header Fields
Some header fields have general applicability for both request and response messages.  
They do not apply to the entity being tranferred, only to the message being transmitted.  
Unrecognized header fields are treated as entity-header fields.

## Request
A request message from a client to a server includes:
- method to be applied to the resource
- identifier of the resource
- protocol version in use  
`Request        = Simple-Request | Full-Request`  
`Simple-Request = "GET" SP Request-URI CRLF`  
`Full-Request   = Request-Line             ; Section 5.1`
`*( General-Header        ; Section 4.3`
`| Request-Header        ; Section 5.2`
`| Entity-Header )       ; Section 7.1`
`CRLF`
`[ Entity-Body ]          ; Section 7.2`   
If an HTTP/1.0 server receives a simple-request, it must answer with a 0.9 simple-response.  
An HTTP/1.0 client capable of receiving a full-response should never generate a simple-request.

### Request Line
The Request-Line begins with a method token, followed by the Request-URI and the protocol version, and ending with CRLF. Elements are separated by space characters:  
`Request-Line = Method SP Request-URI SP HTTP-Version CRLF`  
For simple-request, there is no http-version field and the only available method is GET.

#### Method
Indicates the method to be performed on the resource identified by the request-URI, method is case-sensitive (GET, HEAD, POST, extension-method).  
List of acceptable methods can change dynamically, the client is notified through the return code of the response if a method is not allowed on a resource.  
➠ Servers should return status code 501 (not implemented) if the method is unrecognized or not implemented.

#### Request-URI
Identifies the resource upon which to apply the request.  
`Request-URI    = absoluteURI | abs_path`  
Two options for request-URI depend on the nature of the request:
- absoluteURI form only allowed when the request is being made to a proxy
	- proxy forwards the request and returns the response
	- if request is GET or HEAD and a prior response is cached, proxy may use the cached message (if passes any restrictions in the Expires header field)
	- proxy may forward the request to another proxy or directly to the server specified by the absoluteURI
	- to avoid request loops, proxy must be able to reecognize all of its server names (aliases, local variations, numeric IP address)
- only absolute path of the URI is transmitted with a request-URI used to identify a resource on an origin server or gateway
	- absolute path cannot be empty
	- if none is present in the original URI, it must be given as "/" (the server root)

Request-URI is transmitted as an encoded string where some characters may be escaped.  
The origin server must decode the request-URI in order to properly interpret the request.

### Request Header Fields
Allow the client to pass additional information about the request, and about the client itself, to the server.  
These fields act as request modifiers:  
`Request-Header = Authorization`
`| From`
`| If-Modified-Since`
`| Referer`
`| User-Agent`  
Unrecognized header fields are treated as entity-header fields.

## Response
After receiving and interpreting a request message, a server responds in the form of an HTTP response message:  
`Response        = Simple-Response | Full-Response`  

`Simple-Response = [ Entity-Body ]`  

`Full-Response   = Status-Line`  
`*( General-Header       ; Section 4.3`  
`| Response-Header      ; Section 6.2`  
`| Entity-Header )      ; Section 7.1`  
`CRLF`  
`[ Entity-Body ]         ; Section 7.2`  
If a client sends a full-request and receives a response that does not begin with a status-line, it should assume that the response is a simple-response and parse it accordingly (simple-response consists only of the entity body and is terminated by the server closing the connection)

### Status-Line
It's the first line of a full-response message.  
It consists of the protocol version followed by a numeric status code and its associated textual phrase (each element separated by space characters):  
`Status-Line = HTTP-Version SP Status-Code SP Reason-Phrase CRLF`  
The presence alone of a status-line can distinguish a full-response from a simple-response.

#### Status Code and Reason Phrase
It is a 3 digit integer result code of the attempt to understand and satisfy a request.  
The reason phrase is intended to give a short explanation of the status code.  
First digit of the status-code defines the class of response :
- 1xx: Informational - Not used, but reserved for future use
- 2xx: Success - The action was successfully received, understood, and accepted
- 3xx: Redirection - Further action must be taken in order to complete the request
- 4xx: Client Error - The request contains bad syntax or cannot be fulfilled
- 5xx: Server Error - The server failed to fulfill an apparently valid request  

Individual values of numeric status code (reason phrase is listed but only recommended):
- "200" ; OK
- "201" ; Created
- "202" ; Accepted
- "204" ; No content
- "301" ; Moved permanently
- "302" ; Moved temporarily
- "304" ; Not modified
- "400" ; Bad request
- "401" ; Unauthorized
- "403" ; Forbidden
- "404" ; Not found
- "500" ; Internet Server Error
- "501" ; Not implemented
- "502" ; Bad gateway
- "503" ; Service unavailable

HTTP status code are extensible but these codes are the only one generally recognised.  
HTTP applications must understand the class of any status code (not the status code itself) indicated by the first digit, and treat any unrecognized response as equivalent to the x00 of that class. In such cases, user agents should present to the user the entity returned with the response.

### Response Header Fields
Allow the server to pass additional information about the response which cannot be placed in the status-line.  
`Response-Header = Location`  
`| Server`  
`| WWW-Authenticate`

## Entity
Full-request and full-response messages transfer an entity within some requests and responses.  
It consists of entity-header fields and an entity-body.

### Entity Header Fields
Define optional meta-information about the entity-body or about the resource identified by the request.  
`Entity-Header  = Allow`  
`| Content-Encoding`  
`| Content-Length`  
`| Content-Type`  
`| Expires`  
`| Last-Modified`  
`| extension-header`  
The extension-header mechanism allows additional entity-header fields to be defined without changing the protocol.  
Unrecognized header fields should be ignored by the recipient and forwarded by proxies.

### Entity Body
The entity body sent with an HTTP request or response is in a format and encoding defined by the entity-header fields.  
It is included with a request message only when the request method calls for one.  
HTTP/1.0 requests containing an entity body must include a valid content-lenth header field.  
For response messages, whether or not there is an entity body depends on the request method and the response code.  
- all responses to the HEAD request method must not include a body
- all 1xx, 204, and 304 responses must not include a body

All other responses must include an entity body or a content-length header field defined with a value of zero.

#### Type
When an entity-body is included with a message, its data type is determined via the header fields content-type and content-encoding:  
`entity-body := Content-Encoding( Content-Type( data ) )`  
- Content-type specifies the media type of the underlying data.  
- Content-encoding used to indicate any additional content coding applied to the type (ex for data compression), that is a property of the resource requested. Default for content-encoding is none.

#### Length
The length of the message included in the entity-body can be determined in two ways:
- value in bytes of the content-length header field
- otherwise, determined by the closing of the connection by the server  

Closing the connection cannot be used to determine the end of a request body, since it leaves no possibility for the server to send back a response.  
HTTP/1.0 requests containing an entity body must include a content-length header field.  
➠ if a request contains an entity-body, and the content-length is not specified, and the server cannot calculate the length from the other fiels, it must send a 400 (bad request) response.  

## Method Definition
The set of common methods can be expanded but additional methods cannot be assumed to share the same semantics for separately extanded clients and servers.

### GET
It means: retrieve whatever information, in the form of an entity, is requested by the request-URI.  
- if the request-URI refers to a data-producing process, it is the produced data which shall be returned as the entity in the response, and not the source text of the process.  
Semantics changes to a "conditional GET" if the request message includes an if-modified-since header field
- conditional GET method requests that the identified resource be transferred only if it has been modified since the date given by the if-modified-since header
- conditional GET method is intended to reduce retwork usage by allowing cached entities to be refreshed without requiring multiple requests or transferring unnecessary data  
`GET <request-target>["?"<query>] HTTP/1.1`  
- request-target:identifies the target resource of the request when combined with the information provided in the host header
- query: optional query component preceded by a `?`, often used to carry identifying information in the form of `key=value` pairs  

Sends back a resource with the 200 status code indicating success

### HEAD
Identical to the GET method except that the server must not return any entity-body in the response.  
- the metainformation contained in the HTTP headers in response to a HEAD request should be identical to the information sent in response to a GET request
- this method can be used for obtaining metainformation about the resource identified by the request-URI without tranferring the entity-body itself
- usually used for testing hypertext links for validity, accessibility, and recent modification
- no "conditional HEAD" request  
➠ If and if-modified-since header is included in the HEAD request, should be ignored

### POST
This method is used to request that the destination server accept the entity enclosed in the request as a new subordinate of the resource identified by the request-URI in the request-line.  
POST is designed to allow a uniform method to cover these functions:
- annotation of existing resources;
- posting a message to a bulletin board, newsgroup, mailing list, or similar group of articles;
- providing a block of data to a data-handling process;
- extending a database through an append operation  

`POST <request-target>["?"<query>] HTTP/1.1`  
- request-target: identifies the target resource of the request when combined with the information provided in the host header
	- absolute path in requests to an origin server
	- absolute URL in requests to proxies
- query: optional query component preceded by a `?`, often used to carry identifying information in the form of `key=value` pairs

Actual function performed by POST is determined by the server and is usually dependent on the request-URI.  
A successful POST does not require that the entity be created as a resource on the origin server or made accessible for future reference  
Appropriate response status would be either 200 (ok) or 204 (no content), depending on whether or not the response icludes an entity that describes the result.  
If a resource has been created on the origin server, the response status should be 201 (created) and contain an entity ("text/html") which describes the status of the request and refers to the new resource.  
A valid Content-length is required on all 1.0 POST requests.  
➠ server should respond with a 400 (bad request) message if it cannot determine the length of the request message's content.  
Applications must not cache responses to a POST request.

### DELETE
This method is used to ask the server to delete a specified resource.  
It should only be used to delete data and shouldn't contain a body  
`DELETE <request-target>["?"<query>] HTTP/1.1`
- request-target: identifies the target source of the request when combined with the information provided in the host header
- query: optional query component preceded by a `?`, used to carry identifying information in the form of `key=value` pairs.  

A 204 status response means the request was successful, no additional information needs to be sent back to the client.  
A 200 resposne means the request was successful and the response body includes a representation describing the outcome.  
A 200 response means the request has been accepted and will probably succeed but the resource has not been deleted by the server yet.  


## Status Code Definitions

### Informational 1xx
Indicates a provisional response, consists only of:
- status-line
- optional headers
- terminated by an empty line  
➠ Not a valid response to a HTTP/1.0 request but can be useful for experimental applications

### Successful 2xx
Indicates that the client's request was successfully received, understood, and accepted.  

**200 OK**  
The request has succeeded.  
The information returned with the response is dependent on the method used in the request:
- GET: entity corresponding to the requested resource is sent in the response;
- HEAD: response must only contain the header-information and no entity-body;
- POST: an entity describing or containing the result of the action.  

**201 Created**  
Request has been fulfilled and resulted in a new resource being created (only the POST method can create a new resource)
- the newly create resource can be referenced by the URI returned in the entity of the response
- origin server should create the resource before using this status-code

If action cannot be carried out immediately, the server must include in the response body a description of when the resource will be available  
➠ otherwise, server should respond with 202 (accepted) status code

**202 Accepted**  
The request has been accepted for processing but the processing has not been completed.  
Request may or may not eventually be acted upon (it may be disallowed when processing actually takes place).  
➠ there is no facility for resending a status code from an asynchronous operation such as this.  
The purpose of this response is to allow a server to accept a request for some other process without requiring that the user agent's connection to the server persist until the process is completed.  
- entity returned with this response should include an indication of the request's current status and either a pointer to a status monitor or some estimate of when the user can expect the request to be fulfilled.  

**204 No Content**  
Server has fulfilled the request but there is no new information to send back.  
- if client is a user agent, it should not change its document view from that which cause the request to be generated
- response may include new metainformation in the form of entity headers, which should apply to the document currently in the user agent's active view.  

This response is intended to allow input for scripts or other actions to take place without causing a change to the user agent's active document view

### Redirection 3xx
Indicates that further action needs to be taken by the user agent in order to fulfill the request
- action required may be carried out by the user agent without interaction wit h the user if and only if the method used in the subsequent request is GET or HEAD
- a user agent should never automatically redirect a request more than 5 times (indicated infinite loop)  

**300 Multiple Choices**  
Not directly used by HTTP/1.0 applications but serves as the default for interpreting the 3xx class of responses  
- requested resource is available at one or more locations
- response should include an entity containing a list of resource characteristics and locations from which the user or user agent can choose the one most appropriate (unless it was a HEAD request)
- if the server has a preferred choice, it should include the URL in a location field ➠ user agents may use this field for automatic redirection

**301 Moved Permanently**  
Requested resource has been assigned a new permanent URL and any future reference to that resource should be done using that URL
- clients with link editing capabilites should automatically relink references to the requested URI to the new reference returned by the server
- new URL must be given by the location field in the response
- entity-body of the response should contain a short note with a hyperlink to the new URL (unless HEAD request)
- if 301 status code is in response to a POST method, user agent must not automatically redirect the request, unless can be confirmed by the user  

**302 Moved Temporarily**  
Requested resource resides temporarily under a different URL
- client should continue to use the request-URI for future requests
- URL must be given by the location field in the response
- entity-body of the response should contain a short not with a hyperlink to the new URI (unless HEAD request)
- if 302 status code is received in response to a POST method request, user agent must not automatically redirect the request unless can be confirmed by the user  

**304 Not Modified**  
If the client has performed a conditional GET request and access is allowed, but document has not been modified since the date and time specified in the if-modified-since field, server must respond with this status code and must not send an entity-body to the client
- header fields contained in the response should only include information which is relevant to cache managers or which may have changed independently of the entity's last-modified date
- relevant information: date, server, expires.
- cache should update its cached entity to reflect any new field values given in the 304 response

### Client Error 4xx
Intended for cases in which the client seems to have erred.  
- if client has not completed the request when a 4xx code is received, should immediately cease sending data to the server
- server should include an entity containing an explanation of the error situation (except for HEAD request), and whether is it a temporary or permanent condition
- these status codes are applicable to any request method  

**400 Bad Request**  
Request could not be understood by the server due to malformed syntax.  
Client should not repeat request without modifications.  

**401 Unauthorized**  
The request requires user authentication.  
- response must include WWW-authenticate header field containing a challenge applicable to the requested resource
- client may repeat the request with a suitable authorization header field
- if request already included authorization credentials, 401 response indicates that authorization has been refused for those credentials
- if the 401 response contains the same challenge as the prior response, and user agent has already attempted authorization at least once, the the user should be presented the entity that was given in the response  

**403 Forbidden**  
Server understood the request but is refusing to fulfill it
- authorization will not help and the request should not be repeated
- if request method was not HEAD and server wishes to make public why the request has not been fulfilled, it should describe the reason for refusal in the entity body
- status code commonly used when server does not wish to reveal exactly why the request has been refused or when no other response is applicable  

**404 Not Found**  
Server has not found anything matching the request-URI
- no indication is given of whether the condition is temporary or permanent
- if server does not wish to make this information available to the client, status code 403 can be used instead

### Server Error 5xx
Indicate cases in which the server is aware that is has erred or is incapable of performing the request
- if client has not completed the request when a 5xx code is received, it should immediately cease sending data to the server
- server should include an entity containing an explanation of the error situation, and whether it is a temporary or permanent condition (except when responding to HEAD request)
- response codes applicable to any method and do not require header fields  

**500 Internal Server Error**  
Server encountered an unexpected condition which prevented it from fulfilling the request  

**501 Not Implemented**  
Server does not support the functionaility required to fulfill the request.  
Appropriate response for when the server does not recognize the request method and is not capable of supporting it for any resource  

**502 Bad Gateway**  
The server, while acting as a proxy or gateway, received an invalid response from the upstream server it accessed in attempting to fulfill the request.  

**503 Service Unavailable**  
The server is currently unable to handle the request due to a temporary overloading or maintenance of the server.  
- implied that this is a temporary condition that will be alleviated after some delay.

## Header Field Definitions
For general and entity header fields, both sender and recipient refer to either client or server, depending on who sends and received the message.

### Allow
This entity-header lists the set of methods supported by the resource identified by the request-URI.
- purpose of this field is strictly to inform the recipient of valid methods associated with the resource
- this field is not permitted in a request using the POST method, and if received as part of a POST entity should be ignored  
`Allow          = "Allow" ":" 1#method`  
- this field cannot prevent client from trying other methods but indications given by the allow header field value should be followed
- actual set of allowed methods is defined by the origin server at the time of each request
- a proxy must not modify the allow header field even if it does not understand all the methods specified
- allow header field does not indicate what methods are implemented by the server  

### Authorization
A user agent wishing to authenticate itself with a server (sometimes after receiving 401 response) may include an authorization request-header field with the request
- header field values consist of credentials containing the authentification information of the user agent for the realm of the resource being requested  
`Authorization  = "Authorization" ":" credentials`  
- if a request is authenticated and a realm specified, the same credentials should be valid for all other requests within this realm
- responses to requests containing an authorization field are not cachable

### Content-Encoding
This entity-header field is used as a modifier to the media-type
- when present, its value indicates what additional content coding has been applied to the resource
- thus also what decoding mechanism must be applied in order to obtain the media-type referenced by the content-type header field
- content-encoding primarily used to allow a document to be compressed without losing the identity of its underlying media type  
`Content-Encoding = "Content-Encoding" ":" content-coding`  
- it is a characteristic of the resource identified by the reauest-URI
- typically, resource is stored with this encoding and only decoded before rendering or analogous usage

### Content-Length
This entity-header field indicates the size of the entity-body sent to the recipient
- in decimal number of octets
- for HEAD method, size of the entity-body that would have been sent had the request been a GET  
`Content-Length = "Content-Length" ":" 1*DIGIT`  
- applications should use this field to indicate the size of the entity-body to be transferred, regardless of the media type of the entity
- valid content-length field value is required on all HTTP/1.0 request messages containing an entity body
- any content-length >= 0 is a valid value
- to determine a content-length that is not given, see entity body section

### Content-Type
This entity-header field indicates the media type of the entity-body sent to the recipient
- for HEAD method, the media type that would have been sent had the request been a GET  
`Content-Type   = "Content-Type" ":" media-type`  

### Date
The date general-header field represents the date and time at which the message was originated (same semantics as orig-date in RFC 822)
- field value is an HTTP-date  
`Date           = "Date" ":" HTTP-date`  
- if a message is received via direct connection with the user agent (requests) or the origin server (responses) then the date can be assumed to be the current date at the receiving end
- since date is important for evaluating cached responses, origin servers should always include a date header
- clients should only send a date header field in messages that include an entity body (ex for POST request), but even then it is optional
- a received message which does not have a date header field should be assigned one by the recipient if the message will be cached by the recipient or gatewayed via a protocol which requires a date
- date should represent in theory the moment just before the entity is generated
- in practice, date can be generated at any time during the message origination without affecting its semantic value

### Expires
This entity-header field gives the date/time after which the entity should be considered stale
- applications must not cache this entity beyond the date given
- presence of an expires field does not imply that the original resource will change or cease to exist at, before, or after that time  
`Expires        = "Expires" ":" HTTP-date`  
- if the date given is equal to or earlier than the value of the date header, the recipient must not cache the enclosed entity
- expires field cannot be used to force a user agent to refresh its display or reload a resource
- its semantics only apply to caching mechanisms, which only check a resource's expiration status when a new request for that resource is initiated
- expires field do not apply to history mechanisms by default
- if the entity is still in storage, a history mechanism should display it even if the entity has expired

➠ applications should be tolerant of bad or misinformed implementations of the expires header, a value of zero or and invalid date format should be considered equivalent to an 'expires immediately'

### From
The from request-header field should contain an internet e-mail address for the human user who controls the requesting user agent
- address should be machine-usable  
`From           = "From" ":" mailbox`  
- may be used for logging purposes and as a means for identifying the source of invalid or unwanted requests
- should nto be used as an insecure form of access protection
- robot agents should include this header so that the person responsible for running the robot can be contacted if problems occur on the receiving end
- when request is passed through a proxy, the original issuer's address should be used  
➠ client should not send from header field without the user's approval, user should be able to disable, enable, and modify the value of this field at any time prior to a request

### If-Modified-Since
This request-header field is used with the GET method to make it conditional  
➠ if the requested resource has not been modified since the time specified in this field, a copy of the resource will not be returned from the server, instead a 304 response will be returned without any entity-body  
`If-Modified-Since = "If-Modified-Since" ":" HTTP-date`  
- conditional GET method requests that the identified resource be transferred only if it has been modified since the date given by the if-modified-since header
- the algorithm for determining this includes the following cases
	- if the request would normally result in anything other than a 200 status, or if the passed if-modified-since date is invalid, the response is exactly the same as for a normal GET  
	➠ a date which is later than the server's current time is invalid
	- if the resource has been modified since the if-modified-since date, the response is exactly the same as for a normal GET
	- if the resource has not been modified since a valid if-modified-since date, the server returns a 304 response  
The purpose of this feature is to allow efficient updates of cached information with a minimum amount of transaction overhead

### Last-Modified
This entity-header field indicates the date and time at which the sender believes the resource was last modified
- exact semantics are defined in terms of how the recipient should interpret it  
➠ if the recipient has a copy of this resource which is older than the date given by the last-modified field, that copy should be considered stale  
`Last-Modified  = "Last-Modified" ":" HTTP-date`  
- exact meaning depends of the implementation of the sender and the nature of the original resource
- origin server must not send a last-modified date which is later than the server's time of message origination  
➠ where the resource's last modification would indicate some time in the future, the server must replace that date with the message origination date

### Location
This response-header field defines the exact location of the resource that was identified by the request-URI
- for 3xx responses, the location must indicate the server's preferred URL for automatic redirection to the resource
- only one absolute URL is allowed  
`Location       = "Location" ":" absoluteURI`

### Pragma
This general-header field is used to include implementation-specific directives that may apply to any recipient along the request/response chain
- all pragma directives specify optional behavior from the viewpoint of the protocol
- some systems may require that the behavior be consistent with the directives  
`Pragma           = "Pragma" ":" 1#pragma-directive`  
- when the no-cache directive is present in a request message, an application shoudl forward the request toward the origin server, even if it has a cached copy of what is being requested
- allows a client to insist upon receiving an authoritative response to its request
- also allows a client to refresh a cached copy which is known to be corrupted or stale
- pragma directives must be passed through by a proxy or gateway application since directives may be applicable to all recipients along the request/response chain
- not possible to specify a pragma for a specific recipient but any pragma directive not relevant to a recipient should be ignored by that recipient

### Referer
This request-header field allows the client to specify for the server's benefit, the address (URI) of the resource from which the request-URI was obtained
- allows a server to generate lists of back-links to resources for interest, logging, optimized caching
- allows obsolete or mistyped links to be traced for maintenance
- this field must not be sent if the request-URI was obtained from a source that does not have its own URI such as input from the user keyboard  
`Referer        = "Referer" ":" ( absoluteURI | relativeURI )`  
- if partial URI is given it should be interpreted relative to the request-URI, the URI must not include a fragment  
➠ strongly recommended that the user be able to select whether or not the referer field is sent

### Server
This response-header field contains information about the software used by the origin server to handle the request
- field can contain multiple product tokens and comments identifying the server and any significant subproducts
- by convention, the product tokens are listed in order of their significance for identifying the application  
`Server         = "Server" ":" 1*( product | comment )`  
- if the response is being forwarded through a proxy, the proxy application must not add its data to the product list

### User-Agent
This request-header field contains information about the user agent originating the request
- not required but user-agents should include this field with the requests
- by convention, product tokens are listed in their order of significance for identifying the application  
`User-Agent     = "User-Agent" ":" 1*( product | comment )`  

### WWW-Authenticate
This response-header field msut beincluded in 401 response messages
- field values consist of at least one challenge that indicates authentication scheme and parameters applicable to the request-URI  
`WWW-Authenticate = "WWW-Authenticate" ":" 1#challenge`  
- authentication process is described after
- contents of a challenge may itself contain a comma-separated list of authentication parameters

## Access Authentication
HTTP provides a simple challenge-response authentication mechanism
- used by a server to challenge a client request
- used by a client to provide authentication information  
Uses an extensible case-insensitive token to identify the authentication scheme, followed by a coma-separated list of attribute pairs which carry the parameters necessary for achieving authentication  
`auth-scheme    = token`  
`auth-param     = token "=" quoted-string`  
The 401 response message is used by an origin server to challenge the authorization of a user agent.
- response must include a WWW-Authenticate header field with at least one challenge applicable to the requested resource  
`challenge      = auth-scheme 1*SP realm *( "," auth-param )`  
`realm          = "realm" "=" realm-value`  
`realm-value    = quoted-string`  
- realm attribute (case-insensitive) is required for all authentication schemes which issue a challenge
- real value (case sensitive) defines the protection space, in combination with the canonical root URL of the server being accessed  
➠ these reals partition the protected resources into a set of protection spaces, each with their own authentication scheme/authorization database  

A user agent wishing to authenticate itself with a server may do so by including an authorization header field with the request
- authorization field value consists of credentials containing the authentication information of the user agent for the realm of the resource being requested  
`credentials    = basic-credentials`  
`| ( auth-scheme #auth-param )`  
Domain over which credentials can be automatically applied by user agent is determined by the protection space
- if prior request has been authorized, same credentials can be reused for all other requests within that protection space for a period of time determined by the authentication scheme, parameters, user preference
- single protection space cannot extend outside the scope of its server, unless defined by authentication scheme
- if server does not wish to accept the credentials sent with a request, should return a 403 response
- additional mechanisms may be used (encryption, message encapsulation)
- proxies must be completely transparent regarding user agent authentication ➠ must forward WWW-Authenticate and authorization headers untouched, and must not cache the response to a request containing authorization
- HTTP/1.0 does not provide a means for a client to be authenticated with a proxy

### Basic Authentication Scheme
Based on the model that the user agent must authenticate itself with a user-ID and a password for each realm
- realm-value should be considered an opaque string which can only be compared for equality with other realms on that server
- server will authorize the request only if it can validate the user-ID and password for the protection space of the request-URI  
➠ There are not optional authentication parameters  
Upon recipt of an unauthorized request for a URI within the protection space, server should respond with a challenge:  
`WWW-Authenticate: Basic realm="WallyWorld"`  
➠ here "WallyWorld" is the string assigned by the server to identify the protection space of the request-URI.  

To receive authorization, client sends the user-ID and password, separated by single colon ":", within a base64 encoded string in the credentials  
`basic-credentials = "Basic" SP basic-cookie`  
`basic-cookie      = <base64 [5] encoding of userid-password, except not limited to 76 char/line>`  
`userid-password   = [ token ] ":" *TEXT`  

Basic authentication scheme is a non-secure method of filtering unauthorized access to resources on an HTTP server

## Security Considerations

### Authentication of Clients
Basic authentication is not a secure method of user authentication.  
Does not prevent entity-body from being transmitted in clear text across physical network used as the carrier  
➠ can use additional authentication schemes and encryption mechanisms to increase security

### Safe Methods
User should be aware of any actions they may take which may have unexpected significance to themselves or others
- GET and HEAD methods should never have the significance of taking an action other than retrieval ("safe" methods)
- allows user agents to represent other methods (POST) in a special way so that the user is made aware of the fact that a possibly unsafe action is being requested

### Abuse of Server Log Information
Server saves personal data about a user's requests. People using the HTTP protocol to provide data are responsible for ensuring that such material is not distributed without the persmission of individuals that are identifiable by the published results.

### Transfer of Sensitive Information
HTTP cannot regulate the content of the data that is transferred.  
There is no method to determine the sensitivity of information within the context of any given request.  
➠ applications should supply as much control over this information as possible to the provider of that information  

**Server**  
- revealing the specific software version of the server may allow the server machine to become more vulnerable
- implementors should make the server header field a configurable option

**Referer**  
- this header field allows reading patterns to be studied and reverse links drawn
- its power can be abused if user details are not separated from the information contained in the referer
- even when personal information has been removed, the referer field may indicate a private document's URI whose publication would be inappropriate  

**From**  
- information sent in this field might conflict with user's privacy, and should not be transmitted without the user being able to disable, enable, or modify the contents of the field
- user must be able to set the contents of this field within a user preference or application defaults configuration

### Attacks Based on File and Path Names
Should be careful to restrict the documents returned by HTTP requests to be only those that were intended by the server administrators
- if HTTP server translates HTTP URIs directly into file system calls, the server must take special care not to serve files that were not intended to be delivered to HTTP clients (ex: path traversal)
- HTTP must disallow access to a resource outside those intended to be accessible via the HTTP server
- filed intended for reference only internally to the server (access control files, configuration files, script code) must be protected from inappropriate retrieval since they might contain sensitive information
- minor bugs in HTTP server implementations can turn into security risks
