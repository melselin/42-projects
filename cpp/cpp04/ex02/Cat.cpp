#include "Cat.hpp"

// Default constructor: sets type, allocates brain, prints message
Cat::Cat() : brain(new Brain()) {
    type = "Cat";
    std::cout << "Cat default constructor called\n";
}

// Copy constructor: deep copies brain, prints message
Cat::Cat(const Cat& other) : AAnimal(other) {
    brain = new Brain(*other.brain);
    std::cout << "Cat copy constructor called\n";
}

// Assignment operator: deep copies brain, prints message
Cat& Cat::operator=(const Cat& other) {
    std::cout << "Cat copy assignment operator called\n";
    if (this != &other) {
        AAnimal::operator=(other);
        delete brain;
        brain = new Brain(*other.brain);
    }
    return *this;
}

// Destructor: deletes brain, prints message
Cat::~Cat() {
    delete brain;
    std::cout << "Cat destructor called\n";
}

// Prints Cat's sound
void Cat::makeSound() const {
    std::cout << "Meow~\n";
}

// Sets an idea in brain
void Cat::setIdea(int index, const std::string& idea) {
    brain->setIdea(index, idea);
}

// Gets an idea from brain
std::string Cat::getIdea(int index) const {
    return brain->getIdea(index);
}

