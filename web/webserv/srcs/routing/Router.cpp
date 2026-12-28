#include "../../includes/routing/Router.hpp"

// Router is a pure decision tree. Decides which handler to call, checks
// permissions, and returns an error if Response if preconditions fail.
// Dispatches HTTP Requests to the right callback.

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Constructors & Destructors  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

Router::Router(const ServerConfig& scfg, ErrorHandler& err)
    : _scfg(scfg), _err(err), _fs(err) {
    _err.setServerConfig(&_scfg);
}

Router::~Router() {
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Helper Functions  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

bool Router::_bodyTooLarge(const Request& req, const LocationConfig* loc) const {
    // Prefer location-level limit if set (non-zero), otherwise use server-level
    size_t limit = (loc && loc->client_max_body_size != 0)
                   ? loc->client_max_body_size
                   : _scfg.client_max_body_size;

    if (limit == 0)
        return (false);
    return (req.body.size() > limit);
}

/*╔✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦  Request Handler  ✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦♡✦╗*/

// Based on the 6-step dispatch decision tree (CGI control is moved to HTTP server layer)
Response Router::handle(const Request& req) const {
    // 1. Find matching location → if NULL → 404
    const LocationConfig* loc = _scfg.matchLocation(req.url);
    if (!loc) {
        return (_err.make(404));
    }
    // 2. Redirect
    if (loc->redirect_code != 0) {
        Response res;
        res.statusCode = loc->redirect_code;
        res.reasonPhrase = _err.reasonPhrase(loc->redirect_code);
        res.headerMap["Location"] = loc->redirect_uri;
        return (res);
    }
    // 3. Method check
    if (!loc->methodAllowed(req.method)) {
        return (_err.make(405));
    }
    // 4. Body size
    if (_bodyTooLarge(req, loc)) {
        return (_err.make(413));
    }
    try {
        // 5. Delegate to upload handler if POST with upload_store
        if (req.method == "POST" && !loc->upload_store.empty()) {
            return (_fs.handleUpload(req, *loc));
        }
        // 6. Delegate to FileServer if anything else
        return (_fs.serve(req, *loc));
    } catch (const std::exception& e) {
        return (_err.make(500));
    } catch (...) {
        return (_err.make(500));
    }
}
