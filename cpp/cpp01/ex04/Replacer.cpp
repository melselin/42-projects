#include "Replacer.hpp"
#include <fstream>
#include <sstream>

bool Replacer::replaceInFile(const std::string& filename, const std::string& s1, const std::string& s2) {
    std::ifstream infile(filename.c_str());
    if (!infile) return false;

    std::ostringstream buffer;
    buffer << infile.rdbuf();
    std::string content = buffer.str();
    infile.close();

    std::string replacedContent = replaceAll(content, s1, s2);

    std::ofstream outfile((filename + ".replace").c_str());
    if (!outfile) return false;

    outfile << replacedContent;
    outfile.close();

    return true;
}

std::string Replacer::replaceAll(const std::string& content, const std::string& s1, const std::string& s2) {
    std::string result;
    size_t pos = 0, start = 0;

    while ((pos = content.find(s1, start)) != std::string::npos) {
        result.append(content, start, pos - start);
        result += s2;
        start = pos + s1.length();
    }

    result.append(content, start, content.length() - start);
    return result;
}

