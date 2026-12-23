#include "ScalarConverter.hpp"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>

namespace {

enum LiteralType {
	TYPE_CHAR,
	TYPE_INT,
	TYPE_FLOAT,
	TYPE_DOUBLE,
	TYPE_PSEUDO_FLOAT,
	TYPE_PSEUDO_DOUBLE,
	TYPE_INVALID
};

bool isPseudoFloat(const std::string &s) {
	return s == "nanf" || s == "+inff" || s == "-inff";
}

bool isPseudoDouble(const std::string &s) {
	return s == "nan" || s == "+inf" || s == "-inf";
}

bool isQuotedChar(const std::string &s) {
	return s.size() == 3 && s[0] == '\'' && s[2] == '\'';
}

bool isSingleChar(const std::string &s) {
	return s.size() == 1 && !(s[0] >= '0' && s[0] <= '9');
}

bool hasOnlyDigitsWithOptionalSign(const std::string &s) {
	if (s.empty())
		return false;
	size_t i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (i == s.size())
		return false;
	for (; i < s.size(); ++i) {
		if (s[i] < '0' || s[i] > '9')
			return false;
	}
	return true;
}

LiteralType detectType(const std::string &s) {
	if (s.empty())
		return TYPE_INVALID;
	if (isPseudoFloat(s))
		return TYPE_PSEUDO_FLOAT;
	if (isPseudoDouble(s))
		return TYPE_PSEUDO_DOUBLE;
	if (isQuotedChar(s) || isSingleChar(s))
		return TYPE_CHAR;
	if (hasOnlyDigitsWithOptionalSign(s))
		return TYPE_INT;

	bool hasDot = false;
	bool hasDigit = false;
	bool hasF = false;
	size_t i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	for (; i < s.size(); ++i) {
		if (s[i] >= '0' && s[i] <= '9') {
			hasDigit = true;
		} else if (s[i] == '.') {
			if (hasDot)
				return TYPE_INVALID;
			hasDot = true;
		} else if (s[i] == 'f' && i == s.size() - 1) {
			hasF = true;
		} else {
			return TYPE_INVALID;
		}
	}
	if (!hasDigit)
		return TYPE_INVALID;
	if (hasF)
		return TYPE_FLOAT;
	if (hasDot)
		return TYPE_DOUBLE;
	return TYPE_INVALID;
}

int literalPrecision(const std::string &s) {
	size_t dot = s.find('.');
	if (dot == std::string::npos)
		return 0;
	size_t end = s.size();
	if (!s.empty() && s[s.size() - 1] == 'f')
		end--;
	if (end <= dot + 1)
		return 0;
	return static_cast<int>(end - dot - 1);
}

void printChar(double value) {
	std::cout << "char: ";
	if (std::isnan(value) || std::isinf(value) || value < 0 || value > 127) {
		std::cout << "impossible" << std::endl;
		return ;
	}
	char c = static_cast<char>(value);
	if (c < 32 || c > 126) {
		std::cout << "Non displayable" << std::endl;
		return ;
	}
	std::cout << "'" << c << "'" << std::endl;
}

void printInt(double value) {
	std::cout << "int: ";
	if (std::isnan(value) || std::isinf(value) ||
		value < static_cast<double>(std::numeric_limits<int>::min()) ||
		value > static_cast<double>(std::numeric_limits<int>::max())) {
		std::cout << "impossible" << std::endl;
		return ;
	}
	std::cout << static_cast<int>(value) << std::endl;
}

void printFloat(double value, int precision, bool forceOneDecimal) {
	std::cout << "float: ";
	if (std::isnan(value)) {
		std::cout << "nanf" << std::endl;
		return ;
	}
	if (std::isinf(value)) {
		std::cout << (value < 0 ? "-inff" : "+inff") << std::endl;
		return ;
	}
	if (value < -std::numeric_limits<float>::max() ||
		value > std::numeric_limits<float>::max()) {
		std::cout << "impossible" << std::endl;
		return ;
	}
	if (forceOneDecimal && precision == 0)
		precision = 1;
	std::cout << std::fixed << std::setprecision(precision) << static_cast<float>(value)
			  << "f" << std::endl;
}

void printDouble(double value, int precision, bool forceOneDecimal) {
	std::cout << "double: ";
	if (std::isnan(value)) {
		std::cout << "nan" << std::endl;
		return ;
	}
	if (std::isinf(value)) {
		std::cout << (value < 0 ? "-inf" : "+inf") << std::endl;
		return ;
	}
	if (forceOneDecimal && precision == 0)
		precision = 1;
	std::cout << std::fixed << std::setprecision(precision) << value << std::endl;
}

}

ScalarConverter::ScalarConverter() {}
ScalarConverter::ScalarConverter(const ScalarConverter &) {}
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &) { return *this; }
ScalarConverter::~ScalarConverter() {}

void ScalarConverter::convert(const std::string &literal) {
	LiteralType type = detectType(literal);
	if (type == TYPE_INVALID) {
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
		return ;
	}

	if (type == TYPE_PSEUDO_FLOAT) {
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: " << literal << std::endl;
		std::cout << "double: " << literal.substr(0, literal.size() - 1) << std::endl;
		return ;
	}
	if (type == TYPE_PSEUDO_DOUBLE) {
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: " << literal << "f" << std::endl;
		std::cout << "double: " << literal << std::endl;
		return ;
	}

	double value = 0.0;
	int precision = literalPrecision(literal);
	bool forceOneDecimal = false;

	if (type == TYPE_CHAR) {
		char c = isQuotedChar(literal) ? literal[1] : literal[0];
		value = static_cast<double>(c);
		forceOneDecimal = true;
		precision = 1;
	} else if (type == TYPE_INT) {
		errno = 0;
		char *end = 0;
		long parsed = std::strtol(literal.c_str(), &end, 10);
		if (errno == ERANGE || end == 0 || *end != '\0') {
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			std::cout << "float: impossible" << std::endl;
			std::cout << "double: impossible" << std::endl;
			return ;
		}
		value = static_cast<double>(parsed);
		forceOneDecimal = true;
		precision = 1;
	} else if (type == TYPE_FLOAT) {
		errno = 0;
		char *end = 0;
		float parsed = std::strtof(literal.c_str(), &end);
		if (errno == ERANGE || end == 0 || *end != 'f') {
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			std::cout << "float: impossible" << std::endl;
			std::cout << "double: impossible" << std::endl;
			return ;
		}
		value = static_cast<double>(parsed);
	} else if (type == TYPE_DOUBLE) {
		errno = 0;
		char *end = 0;
		double parsed = std::strtod(literal.c_str(), &end);
		if (errno == ERANGE || end == 0 || *end != '\0') {
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			std::cout << "float: impossible" << std::endl;
			std::cout << "double: impossible" << std::endl;
			return ;
		}
		value = parsed;
	}

	printChar(value);
	printInt(value);
	printFloat(value, precision, forceOneDecimal);
	printDouble(value, precision, forceOneDecimal);
}
