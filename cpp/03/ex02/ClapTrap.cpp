#include "ClapTrap.hpp"

ClapTrap::ClapTrap(std::string name) : _name(name), _hitPoints(10), _energyPoints(10), _attackDamage(0) {
	std::cout << "ClapTrap " << _name << " constructed\n";
}

ClapTrap::ClapTrap(const ClapTrap& src) { *this = src; }

ClapTrap& ClapTrap::operator=(const ClapTrap& rhs) {
	if (this != &rhs) {
		_name = rhs._name;
		_hitPoints = rhs._hitPoints;
		_energyPoints = rhs._energyPoints;
		_attackDamage = rhs._attackDamage;
	}
	return *this;
}

ClapTrap::~ClapTrap() {
	std::cout << "ClapTrap " << _name << " destroyed\n";
}

// actions

void	ClapTrap::attack(const std::string& target) {
	if (_hitPoints <= 0 || _energyPoints <= 0) {
		std::cout << "ClapTrap " << _name << " can't attack no (HP/EP)\n";
		return ;
	}
	--_energyPoints;
	std::cout	<< "ClapTrap " << _name << " attacks " << target
				<< ", causing " << _attackDamage
				<< " point of damage! (EP " << _energyPoints << ")\n";
}

void	ClapTrap::takeDamage(unsigned int amount) {
	if (_hitPoints <= 0) {
		std::cout << _name << " is already KO\n";
		return ;
	}
	_hitPoints -= amount;
	if (_hitPoints < 0) _hitPoints = 0;
	std::cout	<< _name << " takes " << amount
				<< " damage! (HP " << _hitPoints << ")\n";
}

void	ClapTrap::beRepaired(unsigned int amount) {
	if (_hitPoints <= 0 || _energyPoints <= 0) {
		std::cout << _name << " can't repair (no HP/EP)\n";
		return ;
	}
	--_energyPoints;
	_hitPoints += amount;
	std::cout 	<< _name << " repairs " << amount
				<< " HP! (HP " << _hitPoints
				<< ", EP " << _energyPoints << ")\n";
}
