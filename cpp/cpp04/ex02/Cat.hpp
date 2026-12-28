#ifndef CAT_HPP
#define CAT_HPP

#include "AAnimal.hpp"
#include "Brain.hpp"

// Cat class: inherits from AAnimal, has a Brain pointer
class Cat : public AAnimal {
private:
    Brain* brain; // Cat's brain, stores ideas

public:
    Cat(); // Default constructor
    Cat(const Cat& other); // Copy constructor (deep copy)
    Cat& operator=(const Cat& other); // Copy assignment (deep copy)
    ~Cat(); // Destructor (deletes brain)

    void makeSound() const; // Prints Cat's sound
    void setIdea(int index, const std::string& idea); // Sets an idea in brain
    std::string getIdea(int index) const; // Gets an idea from brain
};

#endif

