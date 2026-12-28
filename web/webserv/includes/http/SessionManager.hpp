#ifndef SESSIONMANAGER_HPP
# define SESSIONMANAGER_HPP

#include <ctime>
#include <map>
#include <string>

class SessionManager {
    public:
        struct Session {
            std::map<std::string, std::string> data;
            time_t lastAccess;

            Session() : lastAccess(0) {}
        };

    private:
        std::map<std::string, Session> _sessions;
        time_t _ttlSeconds;
        time_t _lastSweep;
        static const size_t kMaxSessions = 10000;
        static const time_t kSweepIntervalSeconds = 30;

        std::string _generateSessionId() const;
        bool _isExpired(const Session& session, time_t now) const;

        SessionManager(const SessionManager& other);
        SessionManager& operator=(const SessionManager& other);

    public:
        SessionManager();
        explicit SessionManager(time_t ttlSeconds);
        ~SessionManager();

        static std::map<std::string, std::string> parseCookieHeader(const std::string& cookieHeader);

        static std::string urlDecode(const std::string& value);

        std::string getOrCreateSession(const std::map<std::string, std::string>& cookies,
                                        bool& isNew);

        std::map<std::string, std::string>& data(const std::string& sessionId);

        void touch(const std::string& sessionId);

        void destroySession(const std::string& sessionId);

        std::string buildSetCookieHeader(const std::string& sessionId) const;

        static std::string buildExpireCookieHeader();
};

#endif
