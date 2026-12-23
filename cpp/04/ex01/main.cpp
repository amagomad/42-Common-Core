#include "Dog.hpp"
#include "Cat.hpp"
#include <cstdlib>

int main() {
	std::cout << "\n=== Construction tableau ===\n";
	const Animal* zoo[4];
	for (int i = 0; i < 4; ++i)
		zoo[i] = (i < 2) ? (const Animal*) new Dog() : (const Animal*) new Cat();

	std::cout << "\n=== Remplissage d'idées ===\n";
	Dog* d1 = new Dog();
	d1->getBrain()->setIdea(0, "Chase the cat");
	Dog d2(*d1);
	d2.getBrain()->setIdea(0, "Eat a bone");

	std::cout << "d1 idea[0] = " << d1->getBrain()->getIdea(0) << std::endl;
	std::cout << "d2 idea[0] = " << d2.getBrain()->getIdea(0) << std::endl;

	std::cout << "\n=== Destruction tableau ===\n";
	for (int i = 0; i < 4; ++i) delete zoo[i];
	delete d1;

	return 0;
}
