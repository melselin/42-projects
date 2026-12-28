#ifndef BRAIN_HPP
#define BRAIN_HPP

#include <string>
#include <iostream>

// Brain class: stores 100 ideas for Dog/Cat
class Brain {
private:
    std::string ideas[100]; // Array of ideas

public:
    Brain(); // Default constructor
    Brain(const Brain& other); // Copy constructor
    Brain& operator=(const Brain& other); // Copy assignment
    ~Brain(); // Destructor

    void setIdea(int index, const std::string& idea); // Sets an idea
    std::string getIdea(int index) const; // Gets an idea
};

#endif

