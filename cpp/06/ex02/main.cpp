#include "Base.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>

Base *generate(void) {
	int choice = std::rand() % 3;
	if (choice == 0)
		return new A();
	if (choice == 1)
		return new B();
	return new C();
}

void identify(Base *p) {
	if (dynamic_cast<A *>(p)) {
		std::cout << "A" << std::endl;
		return ;
	}
	if (dynamic_cast<B *>(p)) {
		std::cout << "B" << std::endl;
		return ;
	}
	if (dynamic_cast<C *>(p)) {
		std::cout << "C" << std::endl;
		return ;
	}
	std::cout << "Unknown" << std::endl;
}

void identify(Base &p) {
	try {
		(void)dynamic_cast<A &>(p);
		std::cout << "A" << std::endl;
		return ;
	} catch (...) {
	}
	try {
		(void)dynamic_cast<B &>(p);
		std::cout << "B" << std::endl;
		return;
	} catch (...) {
	}
	try {
		(void)dynamic_cast<C &>(p);
		std::cout << "C" << std::endl;
		return;
	} catch (...) {
	}
	std::cout << "Unknown" << std::endl;
}

int main() {
	std::srand(static_cast<unsigned int>(std::time(0)));

	for (int i = 0; i < 5; ++i) {
		Base *p = generate();
		std::cout << "Pointer identify: ";
		identify(p);
		std::cout << "Reference identify: ";
		identify(*p);
		delete p;
	}
	return 0;
}
