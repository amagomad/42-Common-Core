#include "Bureaucrat.hpp"
#include "AForm.hpp"

void Bureaucrat::_assertGradeInRange(int grade) const
{
	if (grade < 1)
		throw Bureaucrat::GradeTooHighException();
	if (grade > 150)
		throw Bureaucrat::GradeTooLowException();
}

Bureaucrat::Bureaucrat(const std::string &name, int grade) : _name(name), _grade(grade)
{
	_assertGradeInRange(_grade);
}

Bureaucrat::Bureaucrat(const Bureaucrat &other) : _name(other._name), _grade(other._grade) {}

Bureaucrat &Bureaucrat::operator=(const Bureaucrat &other)
{
	if (this != &other)
		this->_grade = other._grade;
	return *this;
}

Bureaucrat::~Bureaucrat() {}

const	std::string	&Bureaucrat::getName() const { return _name; }
const int					&Bureaucrat::getGrade() const { return _grade; }

void Bureaucrat::incrementGrade()
{
	_assertGradeInRange(_grade - 1);
	_grade -= 1;
}

void Bureaucrat::decrementGrade()
{
	_assertGradeInRange(_grade + 1);
	_grade += 1;
}

void	Bureaucrat::signForm(AForm &f) const {
	try {
		f.beSigned(*this);
		std::cout << this->getName() << " signed " << f.getName() << std::endl;
	} catch (const std::exception &e) {
		std::cout << this->getName() << " couldn't sign " << f.getName() << " because " << e.what() << std::endl;
	}
}

void Bureaucrat::executeForm(AForm const &f) const
{
	try {
		f.execute(*this);
		std::cout << this->getName() << " executed " << f.getName() << std::endl;
	} catch (const std::exception &e) {
		std::cout << this->getName() << " couldn’t execute " << f.getName()
		<< " because " << e.what() << std::endl;
	}
}

const char *Bureaucrat::GradeTooHighException::what() const throw()
{
	return "Bureaucrat grade is too high";
}

const char *Bureaucrat::GradeTooLowException::what() const throw()
{
	return "Bureaucrat grade is too low";
}

std::ostream &operator<<(std::ostream &os, const Bureaucrat &b)
{
	os << b.getName() << ", bureaucrat grade " << b.getGrade() << ".";
	return os;
}