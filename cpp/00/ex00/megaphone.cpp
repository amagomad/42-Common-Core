#include <iostream>

int	main(int ac, char **av)
{
	if (ac > 1) {
		for (int i = 1; i < ac; i++) {
			bool space = false;
			for (int j = 0; av[i][j]; j++) {
				if (av[i][j] == ' ' || av[i][j] == '\t')
				{
					if (!space) {
						std::cout << " ";
						space = true;
					}
					continue ;
				}
				std::cout << (char)std::toupper(av[i][j]);
				space = false;
			} if (i < ac - 1)
				std::cout << " ";
		}
		std::cout << std::endl;
		return (0);
	}
	std::cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *" << std::endl;
	return (0);
}