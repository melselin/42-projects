#include "AAnimal.hpp"

// Default constructor: sets type and prints message
AAnimal::AAnimal() : type("AAnimal") {
    std::cout << "AAnimal default constructor called\n";
}

// Copy constructor: copies type and prints message
AAnimal::AAnimal(const AAnimal& other) : type(other.type) {
    std::cout << "AAnimal copy constructor called\n";
}

// Assignment operator: copies type and prints message
AAnimal& AAnimal::operator=(const AAnimal& other) {
    std::cout << "AAnimal copy assignment operator called\n";
    if (this != &other)
        type = other.type;
    return *this;
}

// Destructor: prints message
AAnimal::~AAnimal() {
    std::cout << "AAnimal destructor called\n";
}

// Returns type of animal
const std::string& AAnimal::getType() const {
    return type;
}

