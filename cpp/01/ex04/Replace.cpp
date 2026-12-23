#include "Replace.hpp"
#include <iostream>
#include <fstream>

Replace::Replace(const std::string &filename, const std::string &s1, const std::string &s2) : filename(filename), s1(s1), s2(s2) {}

Replace::~Replace() {}

void	Replace::process() {
	std::ifstream infile(this->filename.c_str());
	if(!infile.is_open()) {
		std::cerr << "Error : couldn't open input file" << std::endl;
		return ;
	}

	std::ofstream outfile((this->filename + ".replace").c_str());
	if (!outfile.is_open()) {
		std::cerr << "Error couldn't create/open output file" << std::endl;
		infile.close();
		return ;
	}

	std::string	line;
	while (std::getline(infile, line)) {
		size_t	pos = 0;
		while((pos = line.find(this->s1, pos)) != std::string::npos) {
			line.erase(pos, this->s1.length());
			line.insert(pos, this->s2);
			pos += this->s2.length();
		}
		outfile << line << std::endl;
	}
	
	infile.close();
	outfile.close();
}