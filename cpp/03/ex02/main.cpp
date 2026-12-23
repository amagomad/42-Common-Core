#include "ScavTrap.hpp"
#include "FragTrap.hpp"

int main() {
	ClapTrap  bob("Bob");
	ScavTrap  guard("GateKeeper");
	FragTrap  franky("Franky");

	std::cout << "\n=== Test attacks ===\n";
	bob.attack("dummy");
	guard.attack("dummy");
	franky.attack("dummy");

	std::cout << "\n=== Franky demande un high-five ===\n";
	franky.highFivesGuys();

	std::cout << "\n=== GateKeeper active son mode garde ===\n";
	guard.guardGate();

	std::cout << "\n=== Franky spam until EP 0 ===\n";
	for (int i = 0; i < 105; ++i)
		franky.attack("air");
}
