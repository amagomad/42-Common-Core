#include "AForm.hpp"
#include "Bureaucrat.hpp"

void AForm::_assertGradeInRange(int grade) const {
	if (grade < 1) throw AForm::GradeTooHighException();
	if (grade > 150) throw AForm::GradeTooLowException();
}


AForm::AForm(const std::string &name, int signGrade, int execGrade) : _name(name), _isSigned(false), _signGrade(signGrade), _execGrade(execGrade) {
	_assertGradeInRange(_signGrade);
	_assertGradeInRange(_execGrade);
}

AForm::AForm(const AForm &o) : _name(o._name), _isSigned(o._isSigned), _signGrade(o._signGrade), _execGrade(o._execGrade) {}

AForm &AForm::operator=(const AForm &o) {
	if (this != &o)
	_isSigned = o._isSigned;
	return *this;
}

AForm::~AForm() {}

const std::string &AForm::getName() const { return _name; }
bool AForm::isSigned() const { return _isSigned; }
int AForm::getSignGrade() const { return _signGrade; }
int AForm::getExecGrade() const { return _execGrade; }

void AForm::beSigned(const Bureaucrat &b) {
	if (b.getGrade() > _signGrade)
	throw AForm::GradeTooLowException();
	_isSigned = true;
}

const char *AForm::GradeTooHighException::what() const throw() { return "Form grade too high"; }
const char *AForm::GradeTooLowException::what() const throw() { return "Form grade too low"; }
const char *AForm::NotSignedException::what() const throw() { return "Form not signed"; }

std::ostream &operator<<(std::ostream &os, const AForm &f) {
	os << "AForm(name='" << f.getName() << "', signed=" << (f.isSigned()?"true":"false")
	<< ", signGrade=" << f.getSignGrade() << ", execGrade=" << f.getExecGrade() << ")";
	return os;
}