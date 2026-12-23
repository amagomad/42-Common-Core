#include "Fixed.hpp"
#include <cmath>

Fixed::Fixed() : _value(0) { std::cout << "Default constructor called\n"; }
Fixed::Fixed(const Fixed& o) : _value(o._value) { std::cout << "Copy constructor called\n"; }
Fixed& Fixed::operator=(const Fixed &rhs) {
	std::cout << "Copy assignment operator called\n";
	if (this != &rhs) _value = rhs._value;
	return *this;
}
Fixed::~Fixed() { std::cout << "Destructor called\n"; }

Fixed::Fixed(const int n) {
	std::cout << "Int constructor called\n";
	_value = n << _fbits;
}
Fixed::Fixed(const float f) {
	std::cout << "Float constructor called\n";
	_value = static_cast<int>(roundf(f * (1 << _fbits)));
}

float	Fixed::toFloat() const {
	return static_cast<float>(_value) / (1 << _fbits);
}
int	Fixed::toInt() const {
	return _value >> _fbits;
}

int Fixed::getRawBits() const {
	std::cout << "getRawBits member function called\n";
	return _value;
}
void Fixed::setRawBits(int const raw) { _value = raw; }

std::ostream& operator<<(std::ostream& os, const Fixed& nb) {
	os << nb.toFloat();
	return os;
}