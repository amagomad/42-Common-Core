#include <iostream>
#include "Bureaucrat.hpp"
#include "ShrubberyCreationForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "PresidentialPardonForm.hpp"

static void divider(const std::string &title) { std::cout << "\n==== " << title << " ====\n"; }

int main()
{
	Bureaucrat boss("Boss", 1);
	Bureaucrat intern("Intern", 150);

	divider("Shrubbery");
	ShrubberyCreationForm f1("garden");
	boss.signForm(f1);
	boss.executeForm(f1);

	divider("Robotomy");
	RobotomyRequestForm f2("Bender");
	boss.signForm(f2);
	boss.executeForm(f2);

	divider("Pardon");
	PresidentialPardonForm f3("Alice");
	boss.signForm(f3);
	boss.executeForm(f3);

	divider("Execution denied (not signed)");
	ShrubberyCreationForm f4("yard");
	boss.executeForm(f4);

	divider("Execution denied (too low)");
	ShrubberyCreationForm f5("forest");
	boss.signForm(f5);
	intern.executeForm(f5);
}
