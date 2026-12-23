#ifndef PHONEBOOK_HPP
# define PHONEBOOK_HPP

# include <string>
# include <iostream>
# include <iomanip>

class Contact {
	private :

		std::string	FirstName;
		std::string	LastName;
		std::string	NickName;
		std::string	PhoneNumber;
		std::string	DarkestSecret;

	public :

	// setters

		void	SetFirstName(std::string NewName) { FirstName = NewName; }
		void	SetLastName(std::string NewName) { LastName = NewName; }
		void	SetNickName(std::string NewName) { NickName = NewName; }
		void	SetPhoneNumber(std::string NewPhone) { PhoneNumber = NewPhone; }
		void	SetSecret(std::string NewSecret) { DarkestSecret = NewSecret; }

	// getters

		std::string	GetFirstName() const { return FirstName; }
		std::string GetLastName() const { return LastName; }
		std::string GetNickName() const { return NickName; }
		std::string	GetPhoneNumber() const { return PhoneNumber; }
		std::string	GetSecret() const { return DarkestSecret; }

};

class PhoneBook {
	private :

		Contact contacts[8];
		int		index = 0;

	public :

		void	InitContact();
		void	SearchContact();
		void	printContact(int index);

};

#endif