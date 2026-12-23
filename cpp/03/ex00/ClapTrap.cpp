#include "ClapTrap.hpp"

ClapTrap::ClapTrap(std::string name) : _name(name), _hitPoints(10), _energyPoints(10), _attackDamage(0) {
	std::cout << "ClapTrap " << _name << " constructed\n";
}

ClapTrap::~ClapTrap() {
	std::cout << "ClapTrap " << _name << " destroyed\n";
}

void	ClapTrap::attack(const std::string& target) {
	if (_hitPoints <= 0 || _energyPoints <= 0) {
		std::cout << "ClapTrap " << _name << " can't attack (no HP or energy)\n";
		return ;
	}
	_energyPoints--;
	std::cout	<< "ClapTrap " << _name << " attacks " << target 
				<< ", causing " << _attackDamage << " points of damage! (EP left: "
				<< _energyPoints << ")\n";
}

void	ClapTrap::takeDamage(unsigned int amount) {
	if (_hitPoints <= 0) {
		std::cout << "ClapTrap " << _name << " is already KO\n";
		return ;
	}
	_hitPoints -= amount;
	if (_hitPoints < 0) _hitPoints = 0;
	std::cout	<< "ClapTrap " << _name << " takes " << amount
				<< " damage! (HP now: " << _hitPoints << ")\n";
}

void	ClapTrap::beRepaired(unsigned int amount) {
	if (_hitPoints <= 0 || _energyPoints <= 0) {
		std::cout << "ClapTrap " << _name << " can't repair (no HP or energy)\n";
		return ;
	}
	_energyPoints--;
	_hitPoints += amount;
	std::cout	<< "ClapTrap " << _name << " repairs " << amount
				<< " HP! (HP now: " << _hitPoints << ", EP left: "
				<< _energyPoints << ")\n";
}
