#include "Bureaucrat.hpp"

int main() {
    try {
        Bureaucrat b1("Alice", 2);
        Bureaucrat b2("Bob", 149);
        std::cout << b1 << std::endl;
        std::cout << b2 << std::endl;
        b1.incrementGrade();
        std::cout << b1 << std::endl;
        b2.decrementGrade();
        std::cout << b2 << std::endl;
        // Exception test
        Bureaucrat b3("Charlie", 0);
    } catch (std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    try {
        Bureaucrat b4("Dave", 151);
    } catch (std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    try {
        Bureaucrat b5("Eve", 1);
        b5.incrementGrade();
    } catch (std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    try {
        Bureaucrat b6("Frank", 150);
        b6.decrementGrade();
    } catch (std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    return 0;
}
