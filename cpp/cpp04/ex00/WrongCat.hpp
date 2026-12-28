#ifndef WRONGCAT_HPP
#define WRONGCAT_HPP

#include "WrongAnimal.hpp"

// WrongCat: Inherits from WrongAnimal, but makeSound() is not virtual in base
class WrongCat : public WrongAnimal {
public:
    WrongCat(); // Default constructor
    WrongCat(const WrongCat& other); // Copy constructor
    WrongCat& operator=(const WrongCat& other); // Copy assignment operator
    ~WrongCat(); // Destructor

    void makeSound() const; // Intended to override, but won't work via base pointer
};

#endif

