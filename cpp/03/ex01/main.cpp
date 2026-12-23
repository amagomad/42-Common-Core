#include "ScavTrap.hpp"

int	main() {
	ScavTrap serena("Serena");
	ScavTrap bob("Bob");

	serena.attack("Bob");
	bob.takeDamage(20);

	bob.attack("Serena");
	serena.takeDamage(20);

	serena.beRepaired(20);
	bob.beRepaired(20);

	serena.guardGate();

	for (int i = 0; i < 55; ++i)
		serena.attack("dunno");
}