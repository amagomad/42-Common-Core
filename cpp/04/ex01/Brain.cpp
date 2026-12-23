#include "Brain.hpp"

Brain::Brain() { std::cout << "Brain constructed\n"; }
Brain::Brain(const Brain& src) {
	*this = src;
	std::cout << "Brain copied\n";
}
Brain& Brain::operator=(const Brain& rhs) {
	if (this != &rhs) {
		for (int i = 0; i < 100; i++)
			_ideas[i] = rhs._ideas[i];
	}
	return *this;
}
Brain::~Brain() { std::cout << "Brain destroyed\n"; }

std::string&	Brain::getIdea(int i) { return _ideas[i]; }
void			Brain::setIdea(int i, const std::string& s) { _ideas[i] = s; }