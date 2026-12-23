#include "FragTrap.hpp"

FragTrap::FragTrap(std::string name) : ClapTrap(name) {
	_hitPoints    = 100;
	_energyPoints = 100;
	_attackDamage = 30;
	std::cout << "FragTrap " << _name << " constructed\n";
}

FragTrap::FragTrap(const FragTrap& src) : ClapTrap(src) { *this = src; }

FragTrap& FragTrap::operator=(const FragTrap& rhs) {
	ClapTrap::operator=(rhs);
	return *this;
}

FragTrap::~FragTrap() {
	std::cout << "FragTrap " << _name << " destroyed\n";
}

void FragTrap::highFivesGuys(void) {
	std::cout << "FragTrap " << _name << " requests a HIGH FIVE ✋!\n";
}

void FragTrap::attack(const std::string& target) {
	if (_hitPoints <= 0 || _energyPoints <= 0) {
		std::cout << "FragTrap " << _name << " can’t attack (no HP/EP)\n";
		return;
	}
	--_energyPoints;
	std::cout << "FragTrap " << _name << " launches rockets at " << target
			  << ", dealing " << _attackDamage
			  << " damage! (EP " << _energyPoints << ")\n";
}
