#include "Zombie.hpp"
#include <iostream>

void	randomChump(std::string name);
Zombie*	newZombie(std::string name);

int	main(void)
{
	Zombie*	HeapZombie = newZombie("HeapZombie");
	HeapZombie->announce();
	delete HeapZombie;

	randomChump("StackZombie");

	return (0);
}