#include "ShrubberyCreationForm.hpp"
#include "Bureaucrat.hpp"
#include <fstream>


ShrubberyCreationForm::ShrubberyCreationForm(const std::string &target) : AForm("ShrubberyCreation", 145, 137), _target(target) {}


ShrubberyCreationForm::~ShrubberyCreationForm() {}


void ShrubberyCreationForm::execute(Bureaucrat const &executor) const {
	if (!isSigned()) throw AForm::NotSignedException();
	if (executor.getGrade() > getExecGrade()) throw AForm::GradeTooLowException();

	std::ofstream ofs((_target + "_shrubbery").c_str());
	ofs << " ccee88oo\n";
	ofs << " C8O8O8Q8PoOb o8oo\n";
	ofs << "dOB69QO8PdUOpugoO9bD\n";
	ofs << "CgggbU8OU qOp qOdoUOdcb\n";
	ofs << " 6OuU /p u gcoUodpP\n";
	ofs.close();
}
