#ifndef UTILS_HPP
#define UTILS_HPP

#include <sstream>

inline std::string itoa_s(int n) {
    std::ostringstream ss;
    ss << n;
    return (ss.str());
}
inline std::string itoa_s(size_t n) {
    std::ostringstream ss;
    ss << n;
    return (ss.str());
}

#endif