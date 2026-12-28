#include "ShrubberyCreationForm.hpp"
#include <fstream>
#include <iostream>

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target)
    : AForm("ShrubberyCreationForm", 145, 137), target(target) {}

ShrubberyCreationForm::~ShrubberyCreationForm() {}

void ShrubberyCreationForm::execute(const Bureaucrat& executor) const {
    if (!getIsSigned())
        throw AForm::NotSignedException();
    if (executor.getGrade() > getGradeToExecute())
        throw AForm::GradeTooLowException();
    std::ofstream ofs((target + "_shrubbery").c_str());
    if (!ofs)
        std::cerr << "Could not open file for writing." << std::endl;
    ofs << "   _/_\\_\n"
           "  /     \\\n"
           " /       \\\n"
           "/         \\\n"
           "   | |\n";
    ofs.close();
}
