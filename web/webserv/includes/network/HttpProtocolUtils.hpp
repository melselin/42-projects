#ifndef HTTPPROTOCOLUTILS_HPP
#define HTTPPROTOCOLUTILS_HPP

#include <string>
#include <map>

class HttpProtocolUtils
{
    public:
        // Generic string helpers
        static std::string trimValue(const std::string& value);
        static std::string toLowerCopy(const std::string& value);
        static std::string extractHostName(const std::string& hostHeader);
        static std::string uriExtension(const std::string& uri);

        // Header map helpers
        static const std::string* findHeaderValue(const std::map<std::string, std::string>& headers,
                                                    const std::string& name);
        static void normalizeHeaderMap(std::map<std::string, std::string>& headers);

        // Body encoding helpers
        static std::string decodeChunkedBody(const std::string& chunkedBody);
        static size_t parseContentLength(const std::string& contentLengthHeader);
        static bool isRequestComplete(const std::string& buffer);
        static size_t findFirstRequestEnd(const std::string& buffer);

        static bool hasExpectContinue(const std::string& headerBlock);

    private:
        HttpProtocolUtils();
        HttpProtocolUtils(const HttpProtocolUtils& other);
        HttpProtocolUtils& operator=(const HttpProtocolUtils& other);
};

#endif
