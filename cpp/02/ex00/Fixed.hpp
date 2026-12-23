#ifndef FIXED_HPP
#define FIXED_HPP

class	Fixed {
private:
	int					_value;
	const static int	_fbits = 8;

public:
	Fixed();
	Fixed(const Fixed& other);
	Fixed& operator=(const Fixed& rhs);
	~Fixed();

	int		getRawBits() const;
	void	setRawBits(int const raw);
};

#endif 