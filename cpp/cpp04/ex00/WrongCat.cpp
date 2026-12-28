#include "WrongCat.hpp"

// Default constructor: sets type and prints message
WrongCat::WrongCat() {
    type = "WrongCat";
    std::cout << "WrongCat constructor called" << std::endl;
}

// Copy constructor: copies type and prints message
WrongCat::WrongCat(const WrongCat& other) : WrongAnimal(other) {
    std::cout << "WrongCat copy constructor called" << std::endl;
}

// Assignment operator: copies type and prints message
WrongCat& WrongCat::operator=(const WrongCat& other) {
    std::cout << "WrongCat copy assignment operator called" << std::endl;
    if (this != &other)
        this->type = other.type;
    return *this;
}

// Destructor: prints message
WrongCat::~WrongCat() {
    std::cout << "WrongCat destructor called" << std::endl;
}

// Intended to override WrongAnimal's sound, but won't work via base pointer
void WrongCat::makeSound() const {
    std::cout << "Meow...? (but it won't be called through base class pointer!)" << std::endl;
}

