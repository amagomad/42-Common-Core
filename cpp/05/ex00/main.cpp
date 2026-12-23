#include "Bureaucrat.hpp"

static void	divider(const std::string &title)
{
  std::cout << "\n==== " << title << " ====\n";
}

int		main()
{
	divider("Valid construction + print");
	Bureaucrat a("Alice", 42);
	std::cout << a << std::endl;

	divider("Increment/Decrement");
	a.incrementGrade();
	std::cout << a << std::endl;
	a.decrementGrade();
	std::cout << a << std::endl;

	divider("Boundary checks on construction");
	try {
		Bureaucrat top("Top", 1);
		std::cout << top << std::endl;
		top.incrementGrade();
  	} catch (const std::exception &e) {
	std::cout << "Caught: " << e.what() << std::endl;
	}

	try {
		Bureaucrat low("Low", 150);
		std::cout << low << std::endl;
		low.decrementGrade();
	} catch (const std::exception &e) {
		std::cout << "Caught: " << e.what() << std::endl;
	}

	divider("Invalid construction (too high)");
	try {
		Bureaucrat badHigh("BadHigh", 0);
		(void)badHigh;
	} catch (const std::exception &e) {
		std::cout << "Caught: " << e.what() << std::endl;
	}

	divider("Invalid construction (too low)");
	try {
		Bureaucrat badLow("BadLow", 151);
		(void)badLow;
	} catch (const std::exception &e) {
		std::cout << "Caught: " << e.what() << std::endl;
	}

	return 0;
}