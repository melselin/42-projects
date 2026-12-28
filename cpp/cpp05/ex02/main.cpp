#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

int main() {
    Bureaucrat b1("Alice", 1);
    Bureaucrat b2("Bob", 150);
    ShrubberyCreationForm sForm("home");
    RobotomyRequestForm rForm("Bender");
    PresidentialPardonForm pForm("Ford Prefect");

    b1.signForm(sForm);
    b1.signForm(rForm);
    b1.signForm(pForm);

    b1.executeForm(sForm);
    b1.executeForm(rForm);
    b1.executeForm(pForm);

    b2.signForm(sForm);
    b2.executeForm(sForm);

    return 0;
}
