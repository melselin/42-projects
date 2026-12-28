#include "Dog.hpp"

// Default constructor: sets type, allocates brain, prints message
Dog::Dog() {
    type = "Dog";
    brain = new Brain();
    std::cout << "Dog constructor called" << std::endl;
}

// Copy constructor: deep copies brain, prints message
Dog::Dog(const Dog& other) : Animal(other) {
    brain = new Brain(*other.brain);
    std::cout << "Dog copy constructor called" << std::endl;
}

// Assignment operator: deep copies brain, prints message
Dog& Dog::operator=(const Dog& other) {
    std::cout << "Dog copy assignment operator called" << std::endl;
    if (this != &other) {
        Animal::operator=(other);
        delete brain;
        brain = new Brain(*other.brain);
    }
    return *this;
}

// Destructor: deletes brain, prints message
Dog::~Dog() {
    delete brain;
    std::cout << "Dog destructor called" << std::endl;
}

// Prints Dog's sound
void Dog::makeSound() const {
    std::cout << "Woof!" << std::endl;
}

// Sets an idea in brain
void Dog::setIdea(int index, const std::string& idea) {
    brain->setIdea(index, idea);
}

// Gets an idea from brain
std::string Dog::getIdea(int index) const {
    return brain->getIdea(index);
}

