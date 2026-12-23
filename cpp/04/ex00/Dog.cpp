#include "Dog.hpp"

Dog::Dog() : Animal() {
	_type = "Dog";
	std::cout << "Dog constructed\n";
}

Dog::Dog(const Dog& other) : Animal(other) { *this = other; }
Dog& Dog::operator=(const Dog& rhs) {
	Animal::operator=(rhs);
	return *this;
}
Dog::~Dog() { std::cout << "Dog destroyed\n"; }

void Dog::makeSound() const { std::cout << "Woof! 🐶\n"; }