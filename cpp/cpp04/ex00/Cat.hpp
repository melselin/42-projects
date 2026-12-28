#ifndef CAT_HPP
#define CAT_HPP

#include "Animal.hpp"

// Cat class: inherits from Animal, overrides makeSound()
class Cat : public Animal {
public:
    Cat(); // Default constructor
    Cat(const Cat& other); // Copy constructor
    Cat& operator=(const Cat& other); // Copy assignment operator
    ~Cat(); // Destructor

    void makeSound() const; // Prints Cat's sound
};

#endif

