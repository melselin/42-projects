#include "PhoneBook.hpp"
#include <iostream>

int	main()
{
	PhoneBook		phonebook;
	std::string		command;

	while (true)
	{
		std::cout << "Enter command (ADD, SEARCH, EXIT): ";
		std::getline(std::cin, command);

		if (std::cin.eof())
		{
			std::cout << "\nEOF detected. Exiting..." << std::endl;
			break;
		}
		if (std::cin.fail())
		{
			std::cin.clear();
			std::cout << "\nInput error. Exiting..." << std::endl;
			break;
		}

		if (command == "ADD")
			phonebook.addContact();
		else if (command == "SEARCH")
			phonebook.searchContact();
		else if (command == "EXIT")
			break;
		else if (!command.empty())
			std::cout << "Invalid command." << std::endl;
	}
	return 0;
}
