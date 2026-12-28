#ifndef DOG_HPP
#define DOG_HPP

#include "Animal.hpp"

// Dog class: inherits from Animal, overrides makeSound()
class Dog : public Animal {
public:
    Dog(); // Default constructor
    Dog(const Dog& other); // Copy constructor
    Dog& operator=(const Dog& other); // Copy assignment operator
    ~Dog(); // Destructor

    void makeSound() const; // Prints Dog's sound
};

#endif

