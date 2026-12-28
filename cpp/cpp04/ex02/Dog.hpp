#ifndef DOG_HPP
#define DOG_HPP

#include "AAnimal.hpp"
#include "Brain.hpp"

// Dog class: inherits from AAnimal, has a Brain pointer
class Dog : public AAnimal {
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

