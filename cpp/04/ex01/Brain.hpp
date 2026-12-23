#ifndef BRAIN_HPP
#define BRAIN_HPP

#include <iostream>
#include <string>

class Brain {
private:
	std::string _ideas[100];

public:
	Brain();
	Brain(const Brain& src);
	Brain& operator=(const Brain& rhs);
	~Brain();

	std::string&	getIdea(int i);
	void			setIdea(int i, const std::string& s);
};

#endif