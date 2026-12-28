#include "Dog.hpp"

// Default constructor: sets type, allocates brain, prints message
Dog::Dog() : brain(new Brain()) {
    type = "Dog";
    std::cout << "Dog default constructor called\n";
}

// Copy constructor: deep copies brain, prints message
Dog::Dog(const Dog& other) : AAnimal(other) {
    brain = new Brain(*other.brain);
    std::cout << "Dog copy constructor called\n";
}

// Assignment operator: deep copies brain, prints message
Dog& Dog::operator=(const Dog& other) {
    std::cout << "Dog copy assignment operator called\n";
    if (this != &other) {
        AAnimal::operator=(other);
        delete brain;
        brain = new Brain(*other.brain);
    }
    return *this;
}

// Destructor: deletes brain, prints message
Dog::~Dog() {
    delete brain;
    std::cout << "Dog destructor called\n";
}

// Prints Dog's sound
void Dog::makeSound() const {
    std::cout << "Woof! Woof!\n";
}

// Sets an idea in brain
void Dog::setIdea(int index, const std::string& idea) {
    brain->setIdea(index, idea);
}

// Gets an idea from brain
std::string Dog::getIdea(int index) const {
    return brain->getIdea(index);
}

