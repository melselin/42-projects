#ifndef REPLACER_HPP
#define REPLACER_HPP

#include <string>

class Replacer {
public:
    bool replaceInFile(const std::string& filename, const std::string& s1, const std::string& s2);

private:
    std::string replaceAll(const std::string& content, const std::string& s1, const std::string& s2);
};

#endif

