#include "easyfind.hpp"

#include <deque>
#include <iostream>
#include <list>
#include <vector>

static void testContainer(const char *name, int value) {
	std::cout << "--- " << name << " (find " << value << ") ---" << std::endl;
}

int main() {
	std::vector<int> v;
	v.push_back(10);
	v.push_back(20);
	v.push_back(30);

	std::list<int> l;
	l.push_back(5);
	l.push_back(15);
	l.push_back(25);

	std::deque<int> d;
	d.push_back(7);
	d.push_back(14);
	d.push_back(21);

	try {
		testContainer("vector", 20);
		std::vector<int>::iterator itv = easyfind(v, 20);
		std::cout << "Found: " << *itv << std::endl;
	} catch (const std::exception &e) {
		std::cout << e.what() << std::endl;
	}

	try {
		testContainer("list", 99);
		std::list<int>::iterator itl = easyfind(l, 99);
		std::cout << "Found: " << *itl << std::endl;
	} catch (const std::exception &e) {
		std::cout << e.what() << std::endl;
	}

	try {
		testContainer("deque", 14);
		std::deque<int>::iterator itd = easyfind(d, 14);
		std::cout << "Found: " << *itd << std::endl;
	} catch (const std::exception &e) {
		std::cout << e.what() << std::endl;
	}

	const std::vector<int> cv(v.begin(), v.end());
	try {
		testContainer("const vector", 30);
		std::vector<int>::const_iterator itcv = easyfind(cv, 30);
		std::cout << "Found: " << *itcv << std::endl;
	} catch (const std::exception &e) {
		std::cout << e.what() << std::endl;
	}

	return 0;
}
