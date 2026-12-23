#include "Fixed.hpp"
#include <cmath>

Fixed::Fixed() : _value(0) {
	std::cout << "Default constructor called\n";
}

Fixed::Fixed(const Fixed& other) : _value(other._value) {
	std::cout << "Copy constructor called\n";
}

Fixed& Fixed::operator=(const Fixed& rhs) {
	std::cout << "Copy assignment operator called\n";
	if (this != &rhs)
		_value = rhs._value;
	return *this;
}

Fixed::~Fixed() {
	std::cout << "Destructor called\n";
}

Fixed::Fixed(const int n) {
	std::cout << "Int constructor called\n";
	_value = n << _fbits;
}

Fixed::Fixed(const float f) {
	std::cout << "Float constructor called\n";
	_value = static_cast<int>(roundf(f * (1 << _fbits)));
}

float Fixed::toFloat() const {
	return static_cast<float>(_value) / (1 << _fbits);
}

int Fixed::toInt() const {
	return _value >> _fbits;
}

int Fixed::getRawBits() const {
	std::cout << "getRawBits member function called\n";
	return _value;
}

void Fixed::setRawBits(int const raw) {
	_value = raw;
}

bool Fixed::operator>(Fixed const& rhs)  const { return _value >  rhs._value; }
bool Fixed::operator<(Fixed const& rhs)  const { return _value <  rhs._value; }
bool Fixed::operator>=(Fixed const& rhs) const { return _value >= rhs._value; }
bool Fixed::operator<=(Fixed const& rhs) const { return _value <= rhs._value; }
bool Fixed::operator==(Fixed const& rhs) const { return _value == rhs._value; }
bool Fixed::operator!=(Fixed const& rhs) const { return _value != rhs._value; }

Fixed Fixed::operator+(Fixed const& rhs) const {
	Fixed res;
	res.setRawBits(_value + rhs._value);
	return res;
}

Fixed Fixed::operator-(Fixed const& rhs) const {
	Fixed res;
	res.setRawBits(_value - rhs._value);
	return res;
}

Fixed Fixed::operator*(Fixed const& rhs) const {
	Fixed res;
	long tmp = static_cast<long>(_value) * static_cast<long>(rhs._value);
	res.setRawBits(static_cast<int>(tmp >> _fbits));
	return res;
}

Fixed Fixed::operator/(Fixed const& rhs) const {
	Fixed res;
	if (rhs._value == 0) {
		res.setRawBits(0);
		return res;
	}
	long tmp = (static_cast<long>(_value) << _fbits) / rhs._value;
	res.setRawBits(static_cast<int>(tmp));
	return res;
}

Fixed& Fixed::operator++() {
	_value += 1;
	return *this;
}
Fixed Fixed::operator++(int) {
	Fixed tmp(*this);
	++(*this);
	return tmp;
}
Fixed& Fixed::operator--() {
	_value -= 1;
	return *this;
}
Fixed Fixed::operator--(int) {
	Fixed tmp(*this);
	--(*this);
	return tmp;
}

Fixed& Fixed::min(Fixed& a, Fixed& b) {
	return (a < b) ? a : b;
}
Fixed const& Fixed::min(Fixed const& a, Fixed const& b) {
	return (a < b) ? a : b;
}
Fixed& Fixed::max(Fixed& a, Fixed& b) {
	return (a > b) ? a : b;
}
Fixed const& Fixed::max(Fixed const& a, Fixed const& b) {
	return (a > b) ? a : b;
}

std::ostream& operator<<(std::ostream& os, const Fixed& nb) {
	os << nb.toFloat();
	return os;
}
