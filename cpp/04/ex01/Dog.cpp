#include "Dog.hpp"

Dog::Dog() : Animal() {
	_type = "Dog";
	_brain = new Brain();
	std::cout << "Dog constructed\n";
}

Dog::Dog(const Dog& src) : Animal(src) {
	_brain = new Brain(*src._brain);
	std::cout << "Dog copy-constructed\n";
}

Dog& Dog::operator=(const Dog& rhs) {
	std::cout << "Dog assigned\n";
	if (this != &rhs) {
		Animal::operator=(rhs);
		delete _brain;
		_brain = new Brain(*rhs._brain);
	}
	return *this;
}

Dog::~Dog() {
	delete _brain;
	std::cout << "Dog destroyed\n";
}

void	Dog::makeSound() const { std::cout << "Woof! 🐶\n"; }
Brain*	Dog::getBrain() const { return _brain; }
