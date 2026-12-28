#ifndef AANIMAL_HPP
#define AANIMAL_HPP

#include <string>
#include <iostream>

// Abstract base class for all animals. Cannot be instantiated directly.
class AAnimal {
protected:
    std::string type; // Animal type (e.g., "Dog", "Cat")

public:
    AAnimal(); // Default constructor
    AAnimal(const AAnimal& other); // Copy constructor
    AAnimal& operator=(const AAnimal& other); // Copy assignment
    virtual ~AAnimal(); // Virtual destructor for proper cleanup

    const std::string& getType() const; // Returns the type of the animal

    virtual void makeSound() const = 0; // Pure virtual: must be implemented by derived classes
};

#endif

