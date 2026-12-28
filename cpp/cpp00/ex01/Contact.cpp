#include "Contact.hpp"
#include <iostream>
#include <cctype>

bool	isValidPhoneNumber(const std::string& phone)
{
	if (phone.empty())
		return false;
	for (size_t i = 0; i < phone.length(); i++)
	{
		if (!std::isdigit(phone[i]))
			return false;
	}
	return true;
}

bool Contact::setInfo()
{
    while (true)
    {
        std::cout << "First Name: ";
        std::getline(std::cin, firstName);
        if (std::cin.eof())
            return false;
        if (!firstName.empty())
            break;
        std::cout << "First Name cannot be empty. Please enter again.\n";
    }
    while (true)
    {
        std::cout << "Last Name: ";
        std::getline(std::cin, lastName);
        if (std::cin.eof())
            return false;
        if (!lastName.empty())
            break;
        std::cout << "Last Name cannot be empty. Please enter again.\n";
    }
    while (true)
    {
        std::cout << "Nickname: ";
        std::getline(std::cin, nickname);
        if (std::cin.eof())
            return false;
        if (!nickname.empty())
            break;
        std::cout << "Nickname cannot be empty. Please enter again.\n";
    }
    while (true)
    {
        std::cout << "Phone Number: ";
        std::getline(std::cin, phoneNumber);
        if (std::cin.eof())
            return false;
        if (isValidPhoneNumber(phoneNumber))
            break;
        std::cout << "Phone Number must contain digits only and cannot be empty. Please enter again.\n";
    }
    while (true)
    {
        std::cout << "Darkest Secret: ";
        std::getline(std::cin, darkestSecret);
        if (std::cin.eof())
            return false;
        if (!darkestSecret.empty())
            break;
        std::cout << "Darkest Secret cannot be empty. Please enter again.\n";
    }
    return true;
}

void	Contact::displayContact() const
{
	std::cout << "First Name: " << firstName << std::endl;
	std::cout << "Last Name: " << lastName << std::endl;
	std::cout << "Nickname: " << nickname << std::endl;
	std::cout << "Phone Number: " << phoneNumber << std::endl;
	std::cout << "Darkest Secret: " << darkestSecret << std::endl;
}

std::string	Contact::getField(int i) const
{
	switch (i)
	{
		case 0:
			return firstName;
		case 1:
			return lastName;
		case 2:
			return nickname;
		default:
			return "";
	}
}