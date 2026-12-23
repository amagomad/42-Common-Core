#include "Intern.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

Intern::Intern() {}
Intern::Intern(const Intern &other) { (void)other; }
Intern &Intern::operator=(const Intern &other) { (void)other; return *this; }
Intern::~Intern() {}

static AForm *createShubbery(const std::string &t) { return new ShrubberyCreationForm(t); }
static AForm *createRobotomy(const std::string &t) { return new RobotomyRequestForm(t); }
static AForm *createPardon(const std::string &t) { return new PresidentialPardonForm(t); }

AForm *Intern::makeForm(const std::string &formName, const std::string &target) const {
	const std::string names[3] = {
		"shrubbery creation", "robotomy request", "presidential pardon" };

	AForm *(*creators[3])(const std::string &t) = {
		&createShubbery, &createRobotomy, &createPardon };
	
	for (int i = 0; i < 3; ++i) {
		if (formName == names[i]) {
			std::cout << "Intern creates " << formName << std::endl;
			return creators[i](target);
		}
	}
	std::cout << "Intern couldn't find form: " << formName << std::endl;
	return NULL;
}
