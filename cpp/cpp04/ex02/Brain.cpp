#include "Brain.hpp"

// Default constructor: prints message
Brain::Brain() {
    std::cout << "Brain default constructor called\n";
}

// Copy constructor: copies all ideas, prints message
Brain::Brain(const Brain& other) {
    std::cout << "Brain copy constructor called\n";
    *this = other;
}

// Assignment operator: copies all ideas, prints message
Brain& Brain::operator=(const Brain& other) {
    std::cout << "Brain copy assignment operator called\n";
    if (this != &other) {
        for (int i = 0; i < 100; ++i)
            ideas[i] = other.ideas[i];
    }
    return *this;
}

// Destructor: prints message
Brain::~Brain() {
    std::cout << "Brain destructor called\n";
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

