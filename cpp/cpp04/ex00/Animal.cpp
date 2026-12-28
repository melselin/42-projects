#include "Animal.hpp"

// Default constructor: sets type and prints message
Animal::Animal() : type("Animal") {
    std::cout << "Animal constructor called" << std::endl;
}

// Copy constructor: copies type and prints message
Animal::Animal(const Animal& other) : type(other.type) {
    std::cout << "Animal copy constructor called" << std::endl;
}

// Assignment operator: copies type and prints message
Animal& Animal::operator=(const Animal& other) {
    std::cout << "Animal copy assignment operator called" << std::endl;
    if (this != &other)
        this->type = other.type;
    return *this;
}

// Destructor: prints message
Animal::~Animal() {
    std::cout << "Animal destructor called" << std::endl;
}

// Returns type of animal
std::string Animal::getType() const {
    return type;
}

// Default sound for base Animal
void Animal::makeSound() const {
    std::cout << "* generic animal sound *" << std::endl;
}

