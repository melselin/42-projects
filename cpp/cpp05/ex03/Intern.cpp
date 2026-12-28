
#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"
#include <iostream>

AForm* createShrubbery(const std::string& target) { return new ShrubberyCreationForm(target); }
AForm* createRobotomy(const std::string& target) { return new RobotomyRequestForm(target); }
AForm* createPresidential(const std::string& target) { return new PresidentialPardonForm(target); }

Intern::Intern() {}
Intern::Intern(const Intern& other) { (void)other; }
Intern& Intern::operator=(const Intern& other) { (void)other; return *this; }
Intern::~Intern() {}

AForm* Intern::makeForm(const std::string& formName, const std::string& target) const {
    struct FormPair {
        const char* name;
        AForm* (*create)(const std::string& target);
    };
    static const FormPair forms[] = {
        {"shrubbery creation", createShrubbery},
        {"robotomy request", createRobotomy},
        {"presidential pardon", createPresidential}
    };
    for (size_t i = 0; i < sizeof(forms)/sizeof(forms[0]); ++i) {
        if (formName == forms[i].name) {
            std::cout << "Intern creates " << formName << std::endl;
            return forms[i].create(target);
        }
    }
    std::cout << "Intern: Error, form name '" << formName << "' does not exist." << std::endl;
    return NULL;
}
