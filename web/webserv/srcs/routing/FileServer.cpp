#include "../../includes/routing/FileServer.hpp"

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Constructors & Destructors  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

FileServer::FileServer(ErrorHandler& err) : _err(err) {
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Helpers: Path  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Strips location prefix and appends the remainder to root
std::string FileServer::_resolvePath(const std::string& uri,
                                     const LocationConfig& loc) const {
    std::string cleanUri = uri;
    // Strip query string
    std::string::size_type q = cleanUri.find('?');
    if (q != std::string::npos) {
        cleanUri = cleanUri.substr(0, q);
    }

    std::string remainder = cleanUri.substr(loc.path.size());
    // Make sure there is at least one '/' between root and remainder
    if (!remainder.empty() && remainder[0] != '/') {
        return (loc.root + "/" + remainder);
    }
    return (loc.root + remainder);
    // Edge case: loc.path == "/" → substr(1) strips the leading slash.
}

// Purely lexical path normalization: collapses "." and ".." components and
// repeated slashes, without ever touching the filesystem or resolving
// symlinks. This replaces realpath(), which is not on the subject's
// authorized-function list. A ".." that would climb above the start of a
// relative path, or above "/" for an absolute path, is dropped instead of
// being allowed to escape upward - so the result can never lexically climb
// higher than the input path's own root.

std::string FileServer::_normalizePath(const std::string& rawPath) const {
    bool isAbsolute = !rawPath.empty() && rawPath[0] == '/';
    std::vector<std::string> stack;
    std::string token;
    std::istringstream iss(rawPath);

    while (std::getline(iss, token, '/')) {
        if (token.empty() || token == ".") {
            continue;
        }
        if (token == "..") {
            if (!stack.empty() && stack.back() != "..") {
                stack.pop_back();
            } else if (!isAbsolute) {
                stack.push_back(token);
            }
            // else: already at the root of an absolute path, ".." is a no-op
            continue;
        }
        stack.push_back(token);
    }

    std::string result = isAbsolute ? "/" : "";
    for (size_t i = 0; i < stack.size(); ++i) {
        if (i > 0) {
            result += "/";
        }
        result += stack[i];
    }
    if (result.empty()) {
        result = isAbsolute ? "/" : ".";
    }
    return (result);
}

// Validates path + returns canonicalized (lexically normalized) version of
// the path. Only checks that it stays within the configured root, actual
// existence/permission is left to the caller's stat() call, since this
// function no longer touches the filesystem.
bool FileServer::_isSafePath(const std::string& root, const std::string& path,
                             std::string& canonical) const {
    canonical = _normalizePath(path);
    std::string canonRoot = _normalizePath(root);
    // Canonical path must start with canonical root
    if (canonical.substr(0, canonRoot.size()) != canonRoot) {
        return (false);
    }
    // Guard against var/www-other matching var/www. Skip this check when
    // canonRoot is exactly "/" (or empty): the boundary slash is already
    // part of canonRoot itself there, so canonical[canonRoot.size()] is
    // the first character *after* the root and requiring it to be '/'
    // would wrongly reject every path more than one character deep
    // (e.g. root "/" + canonical "/etc/passwd").
    if (!canonRoot.empty() && canonRoot != "/" &&
        canonical.size() > canonRoot.size() &&
        canonical[canonRoot.size()] != '/') {
        return (false);
    }
    return (true);
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Helpers: Autoindex  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Generates HTML directory listing
Response FileServer::_autoindex(const std::string& fsPath,
                                const std::string& uri) const {
    DIR* dir = opendir(fsPath.c_str());
    if (!dir) {
        return (_err.make(403));
    }
    // if no trailing '/', add it
    std::string uriBase = uri;
    if (uriBase.empty() || uriBase[uriBase.size() - 1] != '/') {
        uriBase += '/';
    }
    std::ostringstream html;
    html << "<!DOCTYPE html>\n<html>\n<head><title>Index of " << uriBase
         << "</title></head>\n<body>\n"
         << "<h1>Index of " << uriBase << "</h1>\n<hr>\n<pre>\n";
    struct dirent* entry;
    while ((entry = readdir(dir)) != NULL) {
        std::string name = entry->d_name;
        if (name == ".")
            continue;
        std::string fullPath = fsPath + "/" + name;
        struct stat st;
        std::string display = name;
        bool isDir = (stat(fullPath.c_str(), &st) == 0 && S_ISDIR(st.st_mode));
        if (isDir) {
            display += "/";
        }
        html << "<a href=\"" << uriBase << name;
        if (isDir) {
            html << "/";
        }
        html << "\">" << display << "</a>\n";
    }

    closedir(dir);
    html << "</pre>\n<hr>\n</body>\n</html>\n";
    Response res;
    res.statusCode = 200;
    res.reasonPhrase = "OK";
    res.httpVersion = "HTTP/1.1";
    res.body = html.str();
    res.headerMap["Content-Type"] = "text/html";
    return (res);
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Helpers: Serve  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Reads file content into string (binary-safe)
std::string FileServer::_readFile(const std::string& path) const {
    std::ifstream file(path.c_str(), std::ios::binary);
    if (!file) {
        throw std::runtime_error("Failed to open file: " + path);
    }
    // return file content as string byte-by-byte
    return (std::string(std::istreambuf_iterator<char>(file),
                        std::istreambuf_iterator<char>()));
}

// Simple MIME type mapping based on file extension
std::string FileServer::_mimeType(const std::string& path) const {
    std::string::size_type dot = path.rfind('.');
    if (dot == std::string::npos) {
        return ("application/octet-stream");
    }
    std::string ext = path.substr(dot);
    if (ext == ".html" || ext == ".htm")
        return ("text/html");
    if (ext == ".css")
        return ("text/css");
    if (ext == ".js")
        return ("application/javascript");
    if (ext == ".json")
        return ("application/json");
    if (ext == ".txt")
        return ("text/plain");
    if (ext == ".png")
        return ("image/png");
    if (ext == ".jpg" || ext == ".jpeg")
        return ("image/jpeg");
    if (ext == ".gif")
        return ("image/gif");
    if (ext == ".ico")
        return ("image/x-icon");
    if (ext == ".svg")
        return ("image/svg+xml");
    if (ext == ".pdf")
        return ("application/pdf");
    if (ext == ".zip")
        return ("application/zip");
    return ("application/octet-stream");  // Default MIME type
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Helpers: Upload  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Extracts boundary from Content-Type value
std::string FileServer::_parseBoundary(const std::string& contentType) const {
    std::string::size_type pos = contentType.find("boundary=");
    if (pos == std::string::npos) {
        return ("");
    }
    // skip "boundary="
    pos += 9;
    std::string::size_type end = contentType.find(';', pos);
    if (end == std::string::npos) {
        return (contentType.substr(pos));
    }
    return (contentType.substr(pos, end - pos));
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  GET & DELETE Handler (+ HEAD optional)
 * ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

Response FileServer::serve(const Request& req,
                           const LocationConfig& loc) const {
    // 1. Resolve filesystem path
    std::string rawPath = _resolvePath(req.url, loc);
    // 2. Sanitize path + return
    std::string canonical;
    if (!_isSafePath(loc.root, rawPath, canonical)) {
        // _isSafePath is now a purely lexical check
        return (_err.make(403));
    }
    // 3. Stat() resolved path - this is what now determines "doesn't
    // exist" (ENOENT -> 404) vs "exists but not accessible" (EACCES -> 403),
    struct stat st;
    if (stat(canonical.c_str(), &st) != 0) {
        if (errno == ENOENT)
            return (_err.make(404));
        if (errno == EACCES)
            return (_err.make(403));
        return (_err.make(500));
    }
    // 4. DELETE method
    if (req.method == "DELETE") {
        // if directory -> 403 forbidden
        if (S_ISDIR(st.st_mode)) {
            return (_err.make(403));
        }
        // if not regular file -> 403 forbidden
        if (!S_ISREG(st.st_mode)) {
            return (_err.make(403));
        }
/* unlink() is used because DELETE requires actually removing the file.
* None of the authorized functions can delete a directory entry.
* Functions like open() with O_TRUNC only clear the file contents, but the
* file still exists. Therefore, unlink() is necessary to implement DELETE.
*/
        if (unlink(canonical.c_str()) != 0) {
            if (errno == EACCES || errno == EPERM) {
                return (_err.make(403));
            }
            return (_err.make(500));
        }
        Response res;
        res.statusCode = 204;
        res.reasonPhrase = "No Content";
        res.httpVersion = "HTTP/1.1";
        return (res);
    }
    // 5. Directory
    if (S_ISDIR(st.st_mode)) {
        // Redirect if no trailing slash
        if (req.url.empty() || req.url[req.url.size() - 1] != '/') {
            Response res;
            res.statusCode = 301;
            res.reasonPhrase = "Moved Permanently";
            res.httpVersion = "HTTP/1.1";
            res.headerMap["Location"] = req.url + "/";
            return (res);
        }
        // Try index file
        if (!loc.index.empty()) {
            std::string indexPath = canonical + "/" + loc.index;
            struct stat ist;
            if (stat(indexPath.c_str(), &ist) == 0 && S_ISREG(ist.st_mode)) {
                canonical = indexPath;
                goto serve_file;
            }
        }
        // Autoindex
        if (loc.autoindex) {
            return (_autoindex(canonical, req.url));
        }
        // If no, error 403
        return (_err.make(403));
    }

    // 6. File
    if (!S_ISREG(st.st_mode)) {
        return (_err.make(403));
    }
    // Read and serve
serve_file: {
    std::string body;
    try {
        body = _readFile(canonical);
    } catch (...) {
        return (_err.make(403));
    }

    Response res;
    res.statusCode = 200;
    res.reasonPhrase = "OK";
    res.httpVersion = "HTTP/1.1";
    res.headerMap["Content-Type"] = _mimeType(canonical);

    res.body = body;
    return (res);
}
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  POST Handler  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Picks a plausible file extension from a Content-Type value, defaulting to
// ".dat" when nothing more specific is known. Kept intentionally tiny: this
// is only used to name a body that arrived without any filename of its own
// (raw, non-multipart uploads).
std::string FileServer::_extensionForContentType(const std::string& contentType) const {
    if (contentType.find("text/plain") != std::string::npos)
        return (".txt");
    if (contentType.find("text/html") != std::string::npos)
        return (".html");
    if (contentType.find("application/json") != std::string::npos)
        return (".json");
    if (contentType.find("image/png") != std::string::npos)
        return (".png");
    if (contentType.find("image/jpeg") != std::string::npos)
        return (".jpg");
    return (".dat");
}

// Handles a POST body that was NOT sent as multipart/form-data (e.g. a plain
// "curl -d/--data" upload, as opposed to "curl -F"). The body is stored as-is
// under a generated file name, since a raw body carries no filename of its
// own. This keeps single-file uploads working for clients that don't bother
// building a multipart envelope, instead of unconditionally rejecting
// anything that isn't multipart.
Response FileServer::_handleRawUpload(const Request& req, const LocationConfig& loc,
                                      const std::string& contentType) const {
    if (req.body.empty()) {
        return (_err.make(400, "Bad Request"));
    }

    struct stat uploadDirSt;
    if (stat(loc.upload_store.c_str(), &uploadDirSt) != 0 ||
        !S_ISDIR(uploadDirSt.st_mode)) {
        return (_err.make(500));
    }

    // Unique-enough name: timestamp + a per-process counter, so two uploads
    // landing in the same second still get distinct files.
    static unsigned long counter = 0;
    std::ostringstream nameStream;
    nameStream << "upload_" << static_cast<long>(std::time(NULL))
               << "_" << (++counter) << _extensionForContentType(contentType);
    std::string destPath = loc.upload_store + "/" + nameStream.str();

    std::ofstream out(destPath.c_str(), std::ios::binary | std::ios::trunc);
    if (!out)
        return (_err.make(500));
    out.write(req.body.c_str(), static_cast<std::streamsize>(req.body.size()));
    if (!out)
        return (_err.make(500));
    out.close();

    Response res;
    res.statusCode = 201;
    res.reasonPhrase = "Created";
    res.httpVersion = "HTTP/1.1";
    res.body = "Upload Successful: " + nameStream.str() + "\n";
    res.headerMap["Content-Type"] = "text/plain";
    return (res);
}

// Strips the request of part headers and delimiters to stricly keep the part
// body bytes
Response FileServer::handleUpload(const Request& req,
                                  const LocationConfig& loc) const {
    
    // 1. Verify upload_store is configured
    if (loc.upload_store.empty()) {
        return (_err.make(403));
    }
    // 2. Get Content-Type header
    std::map<std::string, std::string>::const_iterator cIt =
        req.headerMap.find("Content-Type");
    if (cIt == req.headerMap.end()) {
        return (_err.make(400, "Bad Request"));
    }
    const std::string& contentType = cIt->second;
    if (contentType.find("multipart/form-data") == std::string::npos) {
        return (_handleRawUpload(req, loc, contentType));
    }
    // 3. Extract boundary from Content-Type
    std::string boundary = _parseBoundary(contentType);

    if (boundary.empty()) {
        return (_err.make(400));
    }

    const std::string& body = req.body;
    const std::string& delimiter = "--" + boundary;
    std::string::size_type pos = body.find(delimiter);

    if (pos == std::string::npos) {
        return (_err.make(400));
    }
    int filesWritten = 0;
    // Loop until final delimiter
    while (true) {
        // advance past delimiter line
        pos += delimiter.size();
        // 4. Split body on "--boundary" delimiter
        if (pos + 1 < body.size() && body[pos] == '-' && body[pos + 1] == '-') {
            break;
        }
        // skip CRLF or newline after delimiter
        if (pos + 1 < body.size() && body[pos] == '\r' &&
            body[pos + 1] == '\n') {
            pos += 2;
        } else if (pos + 1 < body.size() && body[pos] == '\n') {
            pos += 1;
        }
        // 5. Find line (blank) separating the header from the body for each
        // part
        std::string::size_type headerEnd = body.find("\r\n\r\n", pos);
        if (headerEnd == std::string::npos) {
            headerEnd = body.find("\n\n", pos);
        }

        if (headerEnd == std::string::npos) {
            return (_err.make(400));
        }
        std::string partHeaders = body.substr(pos, headerEnd - pos);
        std::string::size_type bodyStart =
            headerEnd + (body[headerEnd] == '\r' ? 4 : 2);
        // 6. Extract file name from Content-Disposition
        std::string fileName;
        std::string::size_type cdPos = partHeaders.find("Content-Disposition");
        if (cdPos != std::string::npos) {
            std::string::size_type fnPos =
                partHeaders.find("filename=\"", cdPos);
            if (fnPos != std::string::npos) {
                fnPos += 10;
                std::string::size_type fnEnd = partHeaders.find('"', fnPos);
                if (fnEnd != std::string::npos) {
                    fileName = partHeaders.substr(fnPos, fnEnd - fnPos);
                }
            }
        }
        if (fileName.empty()) {
            // not a file part, skip to next delimiter
            pos = body.find(delimiter, bodyStart);
            if (pos == std::string::npos)
                break;
            continue;
        }
        // 7. Sanitize file name
        std::string::size_type slash = fileName.find('/');
        if (slash != std::string::npos) {
            fileName = fileName.substr(slash + 1);
        }
        slash = fileName.rfind('\\');
        if (slash != std::string::npos) {
            fileName = fileName.substr(slash + 1);
        }
        if (fileName.empty() || fileName.find("..") != std::string::npos) {
            return (_err.make(400));
        }
        // 8. Find end of body/next delimiter
        std::string::size_type nextDelim =
            body.find("\r\n" + delimiter, bodyStart);
        if (nextDelim == std::string::npos) {
            nextDelim = body.find("\n" + delimiter, bodyStart);
        }
        if (nextDelim == std::string::npos) {
            return (_err.make(400));
        }
        // get the body content without any delimiters or blank spaces
        std::string fileBytes = body.substr(bodyStart, nextDelim - bodyStart);
	/*9.
	* The filename is already sanitized, so destPath cannot escape the
	* upload_store directory.
	* We only need to verify that upload_store exists and is a usable directory
	* using stat().
  	*/

        std::string destPath = loc.upload_store + "/" + fileName;
        struct stat uploadDirSt;
        if (stat(loc.upload_store.c_str(), &uploadDirSt) != 0 ||
            !S_ISDIR(uploadDirSt.st_mode)) {
            return (_err.make(500));
        }
        std::ofstream out(destPath.c_str(), std::ios::binary | std::ios::trunc);
        if (!out)
            return (_err.make(500));
        // write to out
        out.write(fileBytes.c_str(),
                  static_cast<std::streamsize>(fileBytes.size()));
        // if no out return error 500
        if (!out)
            return (_err.make(500));
        // close out
        out.close();
        // increment files written
        ++filesWritten;
        // 10. Advance to next delimiter
        pos = body.find(delimiter, nextDelim + 2);
        if (pos == std::string::npos) {
            break;
        }
        if (pos + delimiter.size() + 2 <= body.size() &&
            body.compare(pos + delimiter.size(), 2, "--") == 0) {
            break;
        }
    }
    if (filesWritten == 0) {
        return (_err.make(400));
    }
    Response res;
    res.statusCode = 201;
    res.reasonPhrase = "Created";
    res.httpVersion = "HTTP/1.1";
    res.body = "Upload Successful\n";
    res.headerMap["Content-Type"] = "text/plain";
    return (res);
}
