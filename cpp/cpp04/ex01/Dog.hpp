#ifndef DOG_HPP
#define DOG_HPP

#include "Animal.hpp"
#include "Brain.hpp"

// Dog class: inherits from Animal, has a Brain pointer
class Dog : public Animal {
private:
    Brain* brain; // Dog's brain, stores ideas
public:
    Dog(); // Default constructor
    Dog(const Dog& other); // Copy constructor (deep copy)
    Dog& operator=(const Dog& other); // Copy assignment (deep copy)
    ~Dog(); // Destructor (deletes brain)

    void makeSound() const; // Prints Dog's sound
    void setIdea(int index, const std::string& idea); // Sets an idea in brain
    std::string getIdea(int index) const; // Gets an idea from brain
};

#endif

