#ifndef FIXED_HPP
#define FIXED_HPP

#include <iostream>

class	Fixed{
private:
	int					_value;
	static const int	_fbits = 8;

public:
	Fixed();
	Fixed(const Fixed& other);
	Fixed& operator=(const Fixed& rhs);
	~Fixed();

	Fixed(const int n);
	Fixed(const float f);

	float	toFloat() const;
	int		toInt()   const;

	int		getRawBits() const;
	void	setRawBits(int const raw);
};

std::ostream& operator<<(std::ostream& os, const Fixed& nb);

#endif