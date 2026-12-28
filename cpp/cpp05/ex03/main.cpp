#include "Intern.hpp"
#include "Bureaucrat.hpp"

int main() {
    Intern someRandomIntern;
    Bureaucrat boss("Boss", 1);
    AForm* f1 = someRandomIntern.makeForm("robotomy request", "Bender");
    if (f1) {
        boss.signForm(*f1);
        boss.executeForm(*f1);
        delete f1;
    }
    AForm* f2 = someRandomIntern.makeForm("shrubbery creation", "Garden");
    if (f2) {
        boss.signForm(*f2);
        boss.executeForm(*f2);
        delete f2;
    }
    AForm* f3 = someRandomIntern.makeForm("presidential pardon", "Arthur Dent");
    if (f3) {
        boss.signForm(*f3);
        boss.executeForm(*f3);
        delete f3;
    }
    AForm* f4 = someRandomIntern.makeForm("unknown form", "Nobody");
    if (f4) delete f4;
    return 0;
}
