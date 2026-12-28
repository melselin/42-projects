#include "Brain.hpp"

// Default constructor: prints message
Brain::Brain() {
    std::cout << "Brain constructor called" << std::endl;
}

// Copy constructor: copies all ideas, prints message
Brain::Brain(const Brain& other) {
    std::cout << "Brain copy constructor called" << std::endl;
    for (int i = 0; i < 100; ++i)
        ideas[i] = other.ideas[i];
}

// Assignment operator: copies all ideas, prints message
Brain& Brain::operator=(const Brain& other) {
    std::cout << "Brain copy assignment called" << std::endl;
    if (this != &other) {
        for (int i = 0; i < 100; ++i)
            ideas[i] = other.ideas[i];
    }
    return *this;
}

// Destructor: prints message
Brain::~Brain() {
    std::cout << "Brain destructor called" << std::endl;
}

// Sets an idea at index
void Brain::setIdea(int index, const std::string& idea) {
    if (index >= 0 && index < 100)
        ideas[index] = idea;
}

// Gets an idea at index
std::string Brain::getIdea(int index) const {
    if (index >= 0 && index < 100)
        return ideas[index];
    return "";
}

