#include "Cat.hpp"

// Default constructor: sets type, allocates brain, prints message
Cat::Cat() {
    type = "Cat";
    brain = new Brain();
    std::cout << "Cat constructor called" << std::endl;
}

// Copy constructor: deep copies brain, prints message
Cat::Cat(const Cat& other) : Animal(other) {
    brain = new Brain(*other.brain);
    std::cout << "Cat copy constructor called" << std::endl;
}

// Assignment operator: deep copies brain, prints message
Cat& Cat::operator=(const Cat& other) {
    std::cout << "Cat copy assignment operator called" << std::endl;
    if (this != &other) {
        Animal::operator=(other);
        delete brain;
        brain = new Brain(*other.brain);
    }
    return *this;
}

// Destructor: deletes brain, prints message
Cat::~Cat() {
    delete brain;
    std::cout << "Cat destructor called" << std::endl;
}

// Prints Cat's sound
void Cat::makeSound() const {
    std::cout << "Meow!" << std::endl;
}

// Sets an idea in brain
void Cat::setIdea(int index, const std::string& idea) {
    brain->setIdea(index, idea);
}

// Gets an idea from brain
std::string Cat::getIdea(int index) const {
    return brain->getIdea(index);
}

