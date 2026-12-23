#ifndef RPN_HPP
#define RPN_HPP

#include <string>
#include <vector>

class RPN {
public:
	RPN();
	~RPN();

	int evaluate(const std::string &expr) const;

private:
	bool isOperator(char c) const;
	void applyOperator(std::vector<int> &stack, char op) const;
};

#endif
