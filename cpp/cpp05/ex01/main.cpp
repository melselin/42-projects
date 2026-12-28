#include "Bureaucrat.hpp"
#include "Form.hpp"

int main() {
    Bureaucrat b1("Alice", 2);
    Bureaucrat b2("Bob", 149);
    Form f1("FormA", 3, 10);
    Form f2("FormB", 140, 100);
    std::cout << b1 << std::endl;
    std::cout << b2 << std::endl;
    std::cout << f1 << std::endl;
    std::cout << f2 << std::endl;
    b1.signForm(f1);
    b2.signForm(f1);
    b2.signForm(f2);
    b1.signForm(f2);
    std::cout << f1 << std::endl;
    std::cout << f2 << std::endl;
    // Exception test
    try {
        Form f3("FormC", 0, 10);
    } catch (std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    try {
        Form f4("FormD", 10, 151);
    } catch (std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    return 0;
}
