#include "PhoneBook.hpp"

void	PhoneBook::InitContact()
{
	std::string input;

	if (index > 7)
		index = 0;

	while (1) {
		std::cout << "First Name : ";
		getline(std::cin, input);
		if (!input.empty()) {
			contacts[index].SetFirstName(input);
			break ;
		}
	}
	while (1) {
		std::cout << "Last Name : ";
		getline(std::cin, input);
		if (!input.empty()) {
			contacts[index].SetLastName(input);
			break ;
		}
	}
	while (1) {
		std::cout << "Nick Name : ";
		getline(std::cin, input);
		if (!input.empty()) {
			contacts[index].SetNickName(input);
			break ;
		}
	}
	while (1) {
		std::cout << "Phone Number : ";
		getline(std::cin, input);
		if (!input.empty()) {
			contacts[index].SetPhoneNumber(input);
			break ;
		}
	}
	while (1) {
		std::cout << "Darkest Secret : ";
		getline(std::cin, input);
		if (!input.empty()) {
			contacts[index].SetSecret(input);
			break ;
		}
	}
	index++;
	std::cout << "Contact added to the PhoneBook !" << std::endl;
}

void	printFormatted(std::string str)
{
	if (str.length() > 10)
		std::cout << str.substr(0, 9) << ".";
	else
		std::cout << std::setw(10) << str;
}

void	PhoneBook::printContact(int index)
{
	if (contacts[index].GetFirstName().empty())
		std::cout << "index number " << (index + 1) << " doesn't have any contact saved" << std::endl;
	else {
		std::cout << "First Name : " << contacts[index].GetFirstName() << std::endl;
		std::cout << "Last Name : " << contacts[index].GetLastName() << std::endl;
		std::cout << "Nickname : " << contacts[index].GetNickName() << std::endl;
		std::cout << "Phone Number : " << contacts[index].GetPhoneNumber() << std::endl;
		std::cout << "Darkest Secret : " << contacts[index].GetSecret() << std::endl;
	}
}

void	PhoneBook::SearchContact()
{
	std::string	input;

	std::cout << "\n";
	std::cout << "   index     firstname  lastname   nickname  " << std::endl;
	std::cout << "_____________________________________________" << std::endl;
	std::cout << "|          |          |          |          |" << std::endl;
	for (int i = 0; i < 8; ++i) {
		std::cout << "|" << std::setw(10) << (i + 1) << "|";
		printFormatted(contacts[i].GetFirstName());
		std::cout << "|";
		printFormatted(contacts[i].GetLastName());
		std::cout << "|";
		printFormatted(contacts[i].GetNickName());
		std::cout << "|" << std::endl;
	}
	std::cout << "---------------------------------------------" << "\n" << std::endl;
	std::cout << "Enter index of the desired contact : ";
	getline(std::cin, input);
	if (input.length() == 1 && input[0] >= '1' && input[0] <= '8') {
		int	index = input[0] - '1';
		printContact(index);
	}
	else
		std::cout << "Aborting : Invalid Index" << std::endl;
}


int	main()
{
	std::string	input;
	PhoneBook	Phonebook;

	while (1)
	{
		std::cout << "Enter a command : ";
		getline(std::cin, input);
		if (input == "ADD")
			Phonebook.InitContact();
		else if (input == "SEARCH")
			Phonebook.SearchContact();
		else if (input == "EXIT")
			return (0);
	}
	return (1);
}