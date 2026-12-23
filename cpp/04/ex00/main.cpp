#include "Dog.hpp"
#include "Cat.hpp"

int main() {
	const Animal* meta = new Animal();
	const Animal* dog  = new Dog();
	const Animal* cat  = new Cat();

	std::cout << "\nTypes : "
			  << meta->getType() << " | "
			  << dog->getType()  << " | "
			  << cat->getType()  << "\n\n";

	meta->makeSound();
	dog->makeSound();
	cat->makeSound();

	delete meta;
	delete dog;
	delete cat;
	return 0;
}
