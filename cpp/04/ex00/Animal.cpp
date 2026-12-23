#include "Animal.hpp"

Animal::Animal() : _type("Animal") {
	std::cout << "Animal constructed\n";
}

Animal::Animal(const Animal& other) { *this = other; }
Animal &Animal::operator=(const Animal& rhs) {
	_type = rhs._type;
	return *this;
}
Animal::~Animal() {
	std::cout << "Animal destroyed\n";
}

void Animal::makeSound() const {
	std::cout << "* generic animal sound *\n";
}

std::string Animal::getType() const { return _type; }