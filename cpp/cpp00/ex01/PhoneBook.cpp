#include "PhoneBook.hpp"
#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <cctype>

PhoneBook::PhoneBook() : count(0), index(0) {}

void	PhoneBook::addContact()
{
	contacts[index].setInfo();
	index = (index + 1) % 8;
	if (count < 8)
		count++;
	std::cout << "Contact added!" << std::endl;
}

void	PhoneBook::displayContacts() const
{
	std::cout << std::setw(10) << "Index" << "|"
		<< std::setw(10) << "First Name" << "|"
		<< std::setw(10) << "Last Name" << "|"
		<< std::setw(10) << "Nickname" << std::endl;

	for (int i = 0; i < count; i++)
	{
		std::cout << std::setw(10) << i << "|";
		for (int j = 0; j < 3; j++)
		{
			std::string field = contacts[i].getField(j);
			if (field.length() > 10)
				field = field.substr(0, 9) + ".";
			std::cout << std::setw(10) << field << "|";
		}
		std::cout << std::endl;
	}
}

void	PhoneBook::searchContact() const
{
	if (count == 0)
	{
		std::cout << "PhoneBook is empty." << std::endl;
		return;
	}
	displayContacts();

	std::cout << "Enter index: ";
	std::string input;
	std::getline(std::cin, input);
	if (std::cin.eof())
	{
		std::cout << "\nInput stream closed. Exiting...\n";
		exit(0);
	}
	if (input.length() != 1 || !isdigit(input[0]))
	{
		std::cout << "Invalid index." << std::endl;
		return;
	}

	int i = input[0] - '0';
	if (i < 0 || i >= count)
	{
		std::cout << "Index out of range." << std::endl;
		return;
	}
	contacts[i].displayContact();
}

