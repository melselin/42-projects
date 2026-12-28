#ifndef WRONGANIMAL_HPP
#define WRONGANIMAL_HPP

#include <iostream>

// WrongAnimal: Demonstrates lack of polymorphism (no virtual functions)
class WrongAnimal {
protected:
    std::string type; // Animal type
public:
    WrongAnimal(); // Default constructor
    WrongAnimal(const WrongAnimal& other); // Copy constructor
    WrongAnimal& operator=(const WrongAnimal& other); // Copy assignment operator
    ~WrongAnimal(); // Destructor

    std::string getType() const; // Returns type
    void makeSound() const; // Not virtual: derived classes can't override via base pointer
};

#endif

