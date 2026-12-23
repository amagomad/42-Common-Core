#include "RPN.hpp"

#include <cstdlib>
#include <stdexcept>

RPN::RPN() {}
RPN::~RPN() {}

bool RPN::isOperator(char c) const {
	return c == '+' || c == '-' || c == '*' || c == '/';
}

void RPN::applyOperator(std::vector<int> &stack, char op) const {
	if (stack.size() < 2)
		throw std::runtime_error("Error");
	int rhs = stack.back();
	stack.pop_back();
	int lhs = stack.back();
	stack.pop_back();
	if (op == '+')
		stack.push_back(lhs + rhs);
	else if (op == '-')
		stack.push_back(lhs - rhs);
	else if (op == '*')
		stack.push_back(lhs * rhs);
	else if (op == '/') {
		if (rhs == 0)
			throw std::runtime_error("Error");
		stack.push_back(lhs / rhs);
	}
}

int RPN::evaluate(const std::string &expr) const {
	std::vector<int> stack;

	for (std::string::size_type i = 0; i < expr.size(); ++i) {
		char c = expr[i];
		if (c == ' ' || c == '\t')
			continue;
		if (c >= '0' && c <= '9') {
			stack.push_back(c - '0');
		} else if (isOperator(c)) {
			applyOperator(stack, c);
		} else {
			throw std::runtime_error("Error");
		}
	}

	if (stack.size() != 1)
		throw std::runtime_error("Error");
	return stack.back();
}
