#include "Cat.hpp"

Cat::Cat() : Animal() {
	_type = "Cat";
	_brain = new Brain();
	std::cout << "Cat constructed\n";
}

Cat::Cat(const Cat& src) : Animal(src) {
	_brain = new Brain(*src._brain);
	std::cout << "Cat copy-constructed\n";
}

Cat& Cat::operator=(const Cat& rhs) {
	std::cout << "Cat assigned\n";
	if (this != &rhs) {
		Animal::operator=(rhs);
		delete _brain;
		_brain = new Brain(*rhs._brain);
	}
	return *this;
}

Cat::~Cat() {
	delete _brain;
	std::cout << "Cat destroyed\n";
}

void	Cat::makeSound() const { std::cout << "Meow! 🐱\n"; }
Brain*	Cat::getBrain() const { return _brain; }
