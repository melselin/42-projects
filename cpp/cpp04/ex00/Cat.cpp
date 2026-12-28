#include "Cat.hpp"

// Default constructor: sets type to "Cat" and prints message
Cat::Cat() {
    type = "Cat";
    std::cout << "Cat constructor called" << std::endl;
}

// Copy constructor: copies type and prints message
Cat::Cat(const Cat& other) : Animal(other) {
    std::cout << "Cat copy constructor called" << std::endl;
}

// Assignment operator: copies type and prints message
Cat& Cat::operator=(const Cat& other) {
    std::cout << "Cat copy assignment operator called" << std::endl;
    if (this != &other)
        this->type = other.type;
    return *this;
}

// Destructor: prints message
Cat::~Cat() {
    std::cout << "Cat destructor called" << std::endl;
}

// Prints Cat's sound
void Cat::makeSound() const {
    std::cout << "Meow! 🐱" << std::endl;
}

