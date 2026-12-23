#include "Cat.hpp"

Cat::Cat() : Animal() {
	_type = "Cat";
	std::cout << "Cat constructed\n";
}

Cat::Cat(const Cat& other) : Animal(other) { *this = other; }
Cat& Cat::operator=(const Cat& rhs) {
	Animal::operator=(rhs);
	return *this;
}
Cat::~Cat() { std::cout << "Cat destroyed\n"; }

void Cat::makeSound() const { std::cout << "Meow! 🐱\n"; }