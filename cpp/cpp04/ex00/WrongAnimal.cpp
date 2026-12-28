#include "WrongAnimal.hpp"

// Default constructor: sets type and prints message
WrongAnimal::WrongAnimal() : type("WrongAnimal") {
    std::cout << "WrongAnimal constructor called" << std::endl;
}

// Copy constructor: copies type and prints message
WrongAnimal::WrongAnimal(const WrongAnimal& other) : type(other.type) {
    std::cout << "WrongAnimal copy constructor called" << std::endl;
}

// Assignment operator: copies type and prints message
WrongAnimal& WrongAnimal::operator=(const WrongAnimal& other) {
    std::cout << "WrongAnimal copy assignment operator called" << std::endl;
    if (this != &other)
        this->type = other.type;
    return *this;
}

// Destructor: prints message
WrongAnimal::~WrongAnimal() {
    std::cout << "WrongAnimal destructor called" << std::endl;
}

// Returns type
std::string WrongAnimal::getType() const {
    return type;
}

// Prints WrongAnimal's sound (not virtual)
void WrongAnimal::makeSound() const {
    std::cout << "* wrong generic animal sound *" << std::endl;
}

