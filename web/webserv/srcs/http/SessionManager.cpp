#include "../../includes/http/SessionManager.hpp"

#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <sstream>

// ----------------------------------------------------------------------------
// ~CONSTRUCTOR / DESTRUCTOR
// ----------------------------------------------------------------------------

// 30 minutes of inactivity before a session is considered stale.
static const time_t kDefaultSessionTtlSeconds = 1800;

static unsigned long processEntropy() {
    static const int marker = 0;
    return (reinterpret_cast<unsigned long>(&marker));
}

SessionManager::SessionManager() : _ttlSeconds(kDefaultSessionTtlSeconds), _lastSweep(0) {

    std::srand(static_cast<unsigned int>(time(NULL)) ^ static_cast<unsigned int>(processEntropy()));
}

SessionManager::SessionManager(time_t ttlSeconds) : _ttlSeconds(ttlSeconds), _lastSweep(0) {
    std::srand(static_cast<unsigned int>(time(NULL)) ^ static_cast<unsigned int>(processEntropy()));
}

SessionManager::~SessionManager() {
}

// ----------------------------------------------------------------------------
// ~ID GENERATION
// ----------------------------------------------------------------------------

std::string SessionManager::_generateSessionId() const {
    static unsigned long counter = 0;
    std::ostringstream oss;

    ++counter;
    oss << std::hex << std::setfill('0');
    oss << std::setw(8) << static_cast<unsigned long>(time(NULL));
    oss << std::setw(8) << processEntropy();
    oss << std::setw(8) << counter;
    oss << std::setw(8) << static_cast<unsigned long>(std::rand());
    return (oss.str());
}

bool SessionManager::_isExpired(const Session& session, time_t now) const {
    return (now - session.lastAccess > _ttlSeconds);
}

// ----------------------------------------------------------------------------
// ~COOKIE PARSING / ENCODING HELPERS
// ----------------------------------------------------------------------------

std::map<std::string, std::string> SessionManager::parseCookieHeader(const std::string& cookieHeader) {
    std::map<std::string, std::string> cookies;
    size_t start = 0;

    while (start < cookieHeader.size()) {
        size_t end = cookieHeader.find(';', start);
        if (end == std::string::npos)
            end = cookieHeader.size();

        std::string pair = cookieHeader.substr(start, end - start);

        // Trim surrounding whitespace
        size_t first = pair.find_first_not_of(" \t");
        size_t last = pair.find_last_not_of(" \t");
        if (first != std::string::npos)
            pair = pair.substr(first, last - first + 1);
        else
            pair.clear();

        size_t eq = pair.find('=');
        if (eq != std::string::npos && !pair.empty()) {
            std::string key = pair.substr(0, eq);
            std::string value = pair.substr(eq + 1);
            if (!key.empty())
                cookies[key] = value;
        }

        start = end + 1;
    }
    return (cookies);
}

std::string SessionManager::urlDecode(const std::string& value) {
    std::string decoded;
    decoded.reserve(value.size());

    for (size_t i = 0; i < value.size(); ++i) {
        if (value[i] == '+') {
            decoded += ' ';
        } else if (value[i] == '%' && i + 2 < value.size() &&
                   std::isxdigit(static_cast<unsigned char>(value[i + 1])) &&
                   std::isxdigit(static_cast<unsigned char>(value[i + 2]))) {
            std::string hex = value.substr(i + 1, 2);
            int byte = static_cast<int>(std::strtol(hex.c_str(), NULL, 16));
            decoded += static_cast<char>(byte);
            i += 2;
        } else {
            decoded += value[i];
        }
    }
    return (decoded);
}

// ----------------------------------------------------------------------------
// ~SESSION LOOKUP / LIFECYCLE
// ----------------------------------------------------------------------------

std::string SessionManager::getOrCreateSession(const std::map<std::string, std::string>& cookies,
                                                bool& isNew) {
    time_t now = time(NULL);

    // Sweep expired sessions, but throttled
    if (now - _lastSweep >= kSweepIntervalSeconds) {
        std::map<std::string, Session>::iterator sweepIt = _sessions.begin();
        while (sweepIt != _sessions.end()) {
            if (_isExpired(sweepIt->second, now)) {
                std::map<std::string, Session>::iterator toErase = sweepIt;
                ++sweepIt;
                _sessions.erase(toErase);
            } else {
                ++sweepIt;
            }
        }
        _lastSweep = now;
    }

    std::map<std::string, std::string>::const_iterator cookieIt = cookies.find("session_id");
    if (cookieIt != cookies.end()) {
        std::map<std::string, Session>::iterator sessionIt = _sessions.find(cookieIt->second);
        if (sessionIt != _sessions.end()) {
            sessionIt->second.lastAccess = now;
            isNew = false;
            return (cookieIt->second);
        }
    }

    if (_sessions.size() >= kMaxSessions) {
        std::map<std::string, Session>::iterator lruIt = _sessions.begin();
        for (std::map<std::string, Session>::iterator it = _sessions.begin();
             it != _sessions.end(); ++it) {
            if (it->second.lastAccess < lruIt->second.lastAccess) {
                lruIt = it;
            }
        }
        _sessions.erase(lruIt);
    }

    std::string newId = _generateSessionId();
    Session fresh;
    fresh.lastAccess = now;
    _sessions[newId] = fresh;
    isNew = true;
    return (newId);
}

std::map<std::string, std::string>& SessionManager::data(const std::string& sessionId) {
    return (_sessions[sessionId].data);
}

void SessionManager::touch(const std::string& sessionId) {
    std::map<std::string, Session>::iterator it = _sessions.find(sessionId);
    if (it != _sessions.end())
        it->second.lastAccess = time(NULL);
}

void SessionManager::destroySession(const std::string& sessionId) {
    _sessions.erase(sessionId);
}

// ----------------------------------------------------------------------------
// ~SET-COOKIE HEADER BUILDERS
// ----------------------------------------------------------------------------

std::string SessionManager::buildSetCookieHeader(const std::string& sessionId) const {
    std::ostringstream oss;
    // HttpOnly: the session cookie is never read by JavaScript, so an XSS
    // bug on this site can't exfiltrate it. The demo homepage
    // (www/index.html, #cookie-readout) proves the cookie round-trips by
    // asking the server (fetch("/session-demo")) rather than reading
    // document.cookie.
    oss << "session_id=" << sessionId << "; Path=/; Max-Age=" << _ttlSeconds << "; HttpOnly";
    return (oss.str());
}

std::string SessionManager::buildExpireCookieHeader() {
    return ("session_id=deleted; Path=/; Max-Age=0; HttpOnly");
}
