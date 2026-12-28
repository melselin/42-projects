#include <iostream>
#include <fstream>
#include <sstream>
#include "Replacer.hpp"

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <filename> <s1> <s2>" << std::endl;
        return 1;
    }

    std::string filename = argv[1];
    std::string s1 = argv[2];
    std::string s2 = argv[3];

    if (s1.empty()) {
        std::cerr << "Error: s1 cannot be empty." << std::endl;
        return 1;
    }

    Replacer replacer;
    if (!replacer.replaceInFile(filename, s1, s2)) {
        std::cerr << "An error occurred while processing the file." << std::endl;
        return 1;
    }

    return 0;
}

