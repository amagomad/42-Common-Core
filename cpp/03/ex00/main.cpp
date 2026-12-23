#include "ClapTrap.hpp"

int	main() {
	ClapTrap bob("Bob");
	ClapTrap sid("Sid");

	bob.attack("Sid");
	sid.takeDamage(0);

	sid.attack("Bob");
	bob.takeDamage(3);

	bob.beRepaired(5);

	for (int i = 0; i < 11; ++i)
		bob.attack("air");
}