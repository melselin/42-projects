#include "Dog.hpp"

// Default constructor: sets type to "Dog" and prints message
Dog::Dog() {
    type = "Dog";
    std::cout << "Dog constructor called" << std::endl;
}

// Copy constructor: copies type and prints message
Dog::Dog(const Dog& other) : Animal(other) {
    std::cout << "Dog copy constructor called" << std::endl;
}

// Assignment operator: copies type and prints message
Dog& Dog::operator=(const Dog& other) {
    std::cout << "Dog copy assignment operator called" << std::endl;
    if (this != &other)
        this->type = other.type;
    return *this;
}

// Destructor: prints message
Dog::~Dog() {
    std::cout << "Dog destructor called" << std::endl;
}

// Prints Dog's sound
void Dog::makeSound() const {
    std::cout << "Woof! 🐶" << std::endl;
}

