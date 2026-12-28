#include "../../includes/network/HttpProtocolUtils.hpp"

#include <iostream>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>

// ----------------------------------------------------------------------------
// ~STRING HELPERS
// ----------------------------------------------------------------------------

// Removes leading and trailing whitespace characters from a string
// Returns: A new string with whitespace removed from both ends
std::string HttpProtocolUtils::trimValue(const std::string& value) {
    size_t start = 0;
    while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }

    size_t end = value.size();
    while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }

    return value.substr(start, end - start);
}

// Converts a string to lowercase
// Returns: A new lowercase copy of the string
std::string HttpProtocolUtils::toLowerCopy(const std::string& value) {
    std::string lower = value;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   static_cast<int (*)(int)>(std::tolower));
    return lower;
}

// Extracts the hostname from a Host header value
// Example: "localhost:8080" -> "localhost"
// Returns: The hostname portion before the colon, or the entire string if no colon exists
std::string HttpProtocolUtils::extractHostName(const std::string& hostHeader) {
    size_t colon = hostHeader.find(':');
    if (colon == std::string::npos) {
        return hostHeader;
    }
    return hostHeader.substr(0, colon);
}

// Extracts the file extension (including the leading dot) from a request URI,
// ignoring any query string and refusing to treat a dot in a parent directory
// segment as an extension.
// Returns: The extension (e.g. ".php"), or "" if the URI has none.
std::string HttpProtocolUtils::uriExtension(const std::string& uri) {
    std::string path = uri;
    size_t qLen = path.find('?');
    if (qLen != std::string::npos) {
        path = path.substr(0, qLen);
    }
    size_t dot = path.rfind('.');
    if (dot == std::string::npos) {
        return "";
    }
    size_t slash = path.rfind('/');
    if (slash != std::string::npos && dot < slash) {
        return "";
    }
    return path.substr(dot);
}

// ----------------------------------------------------------------------------
// ~HEADER MAP HELPERS
// ----------------------------------------------------------------------------

// Finds a header value by name using case-insensitive comparison
// Returns: Pointer to the header value if found, NULL otherwise
const std::string* HttpProtocolUtils::findHeaderValue(const std::map<std::string, std::string>& headers,
                                                        const std::string& name) {
    std::string target = HttpProtocolUtils::toLowerCopy(name);
    for (std::map<std::string, std::string>::const_iterator it = headers.begin();
         it != headers.end(); ++it) {
        if (HttpProtocolUtils::toLowerCopy(it->first) == target) {
            return &it->second;
        }
    }
    return NULL;
}

void HttpProtocolUtils::normalizeHeaderMap(std::map<std::string, std::string>& headers) {
    std::map<std::string, std::string> normalized;
    for (std::map<std::string, std::string>::iterator it = headers.begin(); it != headers.end(); ++it) {
        std::string key = trimValue(it->first);
        std::string value = trimValue(it->second);
        normalized[key] = value;
    }
    headers.swap(normalized);
}

// ----------------------------------------------------------------------------
// ~BODY ENCODING HELPERS
// ----------------------------------------------------------------------------

// Decodes Transfer-Encoding: chunked body
// Processes hex chunk sizes and extracts data until 0-chunk marker
// Returns: Decoded body content, or empty string if decoding fails
std::string HttpProtocolUtils::decodeChunkedBody(const std::string& chunkedBody) {
    std::string out;
    size_t i = 0;

    while (i < chunkedBody.size()) {
        // Find CRLF that ends the chunk size line
        size_t lineEnd = chunkedBody.find("\r\n", i);
        if (lineEnd == std::string::npos) {
            break;  // Incomplete chunk size
        }

        // Parse hex chunk size
        std::string lenStr = chunkedBody.substr(i, lineEnd - i);
        unsigned long chunkSize = strtoul(lenStr.c_str(), NULL, 16);
        i = lineEnd + 2;

        // Zero-size chunk marks the end
        if (chunkSize == 0) {
            break;
        }

        // Safety check: ensure we have enough data for this chunk
        if (i + chunkSize > chunkedBody.size()) {
            break;  // Incomplete chunk data
        }

        // Append chunk data to output
        out.append(chunkedBody.substr(i, chunkSize));
        i += chunkSize;

        // Skip CRLF after chunk data
        if (i + 2 <= chunkedBody.size() && chunkedBody.substr(i, 2) == "\r\n") {
            i += 2;
        } else {
            break;  // Malformed chunk (missing CRLF)
        }
    }

    return out;
}

// Parses Content-Length header value
// Handles whitespace and validates numeric value
// Returns: Parsed size in bytes, or (size_t)-1 if parsing fails
size_t HttpProtocolUtils::parseContentLength(const std::string& contentLengthHeader) {
    std::string trimmed = contentLengthHeader;

    // Trim leading whitespace
    size_t start = 0;
    while (start < trimmed.size() && std::isspace(static_cast<unsigned char>(trimmed[start]))) {
        ++start;
    }

    // Trim trailing whitespace
    size_t end = trimmed.size();
    while (end > start && std::isspace(static_cast<unsigned char>(trimmed[end - 1]))) {
        --end;
    }

    if (start >= end) {
        return static_cast<size_t>(-1);  // Empty or whitespace-only
    }

    trimmed = trimmed.substr(start, end - start);

    // Validate: should only contain digits
    for (size_t i = 0; i < trimmed.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(trimmed[i]))) {
            return static_cast<size_t>(-1);  // Invalid character
        }
    }

    // Convert to size_t
    return static_cast<size_t>(std::atoi(trimmed.c_str()));
}

// Checks whether a header block asks for "Expect: 100-continue".
// Header name/value matching is case-insensitive per RFC 7231.
bool HttpProtocolUtils::hasExpectContinue(const std::string& headerBlock) {
    std::string lower = toLowerCopy(headerBlock);
    size_t pos = lower.find("expect:");
    if (pos == std::string::npos) {
        return false;
    }
    size_t lineEnd = lower.find("\r\n", pos);
    if (lineEnd == std::string::npos) {
        lineEnd = lower.size();
    }
    return lower.substr(pos, lineEnd - pos).find("100-continue") != std::string::npos;
}

// ----------------------------------------------------------------------------
// ~PIPELINING SUPPORT
// ----------------------------------------------------------------------------

// Checks if a complete HTTP request has been received
// Returns: true if the request is complete, false otherwise
bool HttpProtocolUtils::isRequestComplete(const std::string& buffer) {
    size_t headerEnd = buffer.find("\r\n\r\n");
    if (headerEnd == std::string::npos) {
        return false;
    }
    std::string headerBlock = buffer.substr(0, headerEnd);
    std::string lowerHeaderBlock = toLowerCopy(headerBlock);
    // If Transfer-Encoding: chunked is present, check for terminating 0-size chunk (\r\n0\r\n\r\n)
    if (lowerHeaderBlock.find("transfer-encoding: chunked") != std::string::npos ||
        lowerHeaderBlock.find("transfer-encoding:\tchunked") != std::string::npos) {
        // look for last-chunk marker
        if (buffer.find("\r\n0\r\n\r\n", headerEnd + 4) != std::string::npos) {
            return true;
        }
        return false;
    }

    size_t contentLengthPos = lowerHeaderBlock.find("content-length:");
    if (contentLengthPos == std::string::npos) {
        return true;
    }
    size_t valueStart = contentLengthPos + std::strlen("content-length:");
    while (valueStart < headerBlock.size() && (headerBlock[valueStart] == ' ' || headerBlock[valueStart] == '\t')) {
        ++valueStart;
    }

    // headerBlock is buffer.substr(0, headerEnd)  it does NOT include
    // the "\r\n\r\n" that ends the headers.
    size_t valueEnd = headerBlock.find("\r\n", valueStart);
    if (valueEnd == std::string::npos) {
        valueEnd = headerBlock.size();
    }

    std::string value = headerBlock.substr(valueStart, valueEnd - valueStart);
    size_t bodyLength = parseContentLength(value);
    if (bodyLength == static_cast<size_t>(-1)) {
        // Invalid Content-Length: treat headers as complete and let request validation return 400
        return true;
    }
    size_t receivedBodyLength = buffer.size() - (headerEnd + 4);
    return receivedBodyLength >= bodyLength;
}

// Finds where the first complete HTTP request ends in the buffer
// Returns: byte offset after the first complete request, 0 if no complete request found
size_t HttpProtocolUtils::findFirstRequestEnd(const std::string& buffer) {
    size_t headerEnd = buffer.find("\r\n\r\n");

    if (headerEnd == std::string::npos) {
        return 0;  // Incomplete headers
    }
    std::string headerBlock = buffer.substr(0, headerEnd);
    std::string lowerHeaderBlock = toLowerCopy(headerBlock);

    // If Transfer-Encoding: chunked, look for terminating 0-chunk marker
    if (lowerHeaderBlock.find("transfer-encoding: chunked") != std::string::npos ||
        lowerHeaderBlock.find("transfer-encoding:\tchunked") != std::string::npos) {
        size_t chunkEnd = buffer.find("\r\n0\r\n\r\n", headerEnd + 4);
        if (chunkEnd != std::string::npos) {
            return chunkEnd + 7;  // "\r\n0\r\n\r\n" is 7 bytes - include all of it
        }
        return 0;  // Incomplete chunked body
    }
    // No Content-Length means headers only
    size_t contentLengthPos = lowerHeaderBlock.find("content-length:");
    if (contentLengthPos == std::string::npos) {
        return headerEnd + 4;  // Return position after "\r\n\r\n"
    }
    size_t valueStart = contentLengthPos + std::strlen("content-length:");

    while (valueStart < headerBlock.size() && (headerBlock[valueStart] == ' ' || headerBlock[valueStart] == '\t')) {
        ++valueStart;
    }

    size_t valueEnd = headerBlock.find("\r\n", valueStart);
    if (valueEnd == std::string::npos) {
        valueEnd = headerBlock.size();
    }
    std::string value = headerBlock.substr(valueStart, valueEnd - valueStart);
    size_t bodyLength = parseContentLength(value);

    if (bodyLength == static_cast<size_t>(-1)) {
        // Invalid Content-Length: pass header-only request to parser for 400 generation
        return headerEnd + 4;
    }
    size_t requestEnd = headerEnd + 4 + bodyLength;    
    // Check if we have the full body
    if (buffer.size() >= requestEnd) {
        return requestEnd;
    }
    return 0;  // Incomplete body
}
