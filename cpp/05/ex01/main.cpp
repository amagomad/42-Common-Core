#include <iostream>
#include "Bureaucrat.hpp"
#include "Form.hpp"

static void divider(const std::string &title) {
	std::cout << "\n==== " << title << " ====\n";
}

int main()
{
	divider("Form construction + print");
	Form f1("Tax-42", 50, 10);
	std::cout << f1 << std::endl;

	divider("Valid sign (grade high enough)");
	Bureaucrat bob("Bob", 30);
	bob.signForm(f1);
	std::cout << f1 << std::endl;

	divider("Invalid sign (too low)");
	Form f2("Secret-Doc", 5, 5);
	Bureaucrat jim("Jim", 42);
	jim.signForm(f2);
	std::cout << f2 << std::endl;

	divider("Invalid construction (grades out of range)");
	try { Form bad("BadForm", 0, 10); } catch (const std::exception &e) { std::cout << "Caught: " << e.what() << std::endl; }
	try { Form bad2("BadForm2", 151, 10); } catch (const std::exception &e) { std::cout << "Caught: " << e.what() << std::endl; }

	return 0;
}