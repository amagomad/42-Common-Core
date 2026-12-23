#include <iostream>
#include "Fixed.hpp"

Fixed::Fixed() : _value(0) {
	std::cout << "Default constructor called\n";
}

Fixed::Fixed(const Fixed& other) : _value(other._value) {
	std::cout << "Copy constructor called\n";
}

Fixed& Fixed::operator=(const Fixed& rhs) {
	std::cout << "Copy assignment operator called\n";
	if (this != &rhs)
		this->_value = rhs._value;
	return *this;
}

Fixed::~Fixed() {
	std::cout << "Destructor called\n";
}

	// Rawbits

int	Fixed::getRawBits() const {
	std::cout << "getRawBits member function called\n";
	return this->_value;
}

void	Fixed::setRawBits(int const raw) {
	this->_value = raw;
}