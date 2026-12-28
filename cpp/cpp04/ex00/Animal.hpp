#ifndef ANIMAL_HPP
#define ANIMAL_HPP

#include <iostream>

// Base class for all animals. Used to demonstrate polymorphism.
class Animal {
protected:
    std::string type; // Animal type (e.g., "Dog", "Cat")
public:
    Animal(); // Default constructor
    Animal(const Animal& other); // Copy constructor
    Animal& operator=(const Animal& other); // Copy assignment operator
    virtual ~Animal(); // Virtual destructor for proper cleanup

    std::string getType() const; // Returns the type of the animal
    virtual void makeSound() const; // Virtual: overridden in derived classes
};

#endif

