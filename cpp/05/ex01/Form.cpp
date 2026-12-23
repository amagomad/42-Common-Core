#include "Form.hpp"
#include "Bureaucrat.hpp"

void Form::_assertGradeInRange(int grade) const {
	if (grade < 1)
		throw Form::GradeTooHighException();
	if (grade > 150)
		throw Form::GradeTooLowException();
}

Form::Form(const std::string &name, int signGrade, int execGrade) : _name(name), _isSigned(false), _signGrade(signGrade), _execGrade(execGrade) {
	_assertGradeInRange(_signGrade);
	_assertGradeInRange(_execGrade);
}

Form::Form(const Form &other) : _name(other._name), _isSigned(other._isSigned), _signGrade(other._signGrade), _execGrade(other._execGrade) { }

Form &Form::operator=(const Form &other)
{
	if (this != &other)
		this->_isSigned = other._isSigned;
	return *this;
}

Form::~Form() {}

const std::string	&Form::getName() const { return(_name); }
bool 				Form::isSigned() const { return(_isSigned); }
int					Form::getSignGrade() const { return(_signGrade); }
int					Form::getExecGrade() const { return(_execGrade); }

void Form::beSigned(const Bureaucrat &b)
{
	if (b.getGrade() > _signGrade)
		throw Form::GradeTooLowException();
	_isSigned = true;
}

const char *Form::GradeTooHighException::what() const throw() {
	return "Form grade is too high";
}

const char *Form::GradeTooLowException::what() const throw() {
	return "Form grade is too low";
}

std::ostream &operator<<(std::ostream &os, const Form &f) {
	os	<< "Form( name ='" << f.getName()
		<< "', signed=" << (f.isSigned() ? "true" : "false")
		<< ", signGrade=" << f.getSignGrade()
		<< ", execGrade=" << f.getExecGrade()
		<< " )";
	return os;
}