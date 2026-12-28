#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "Brain.hpp"

int main() {
    // ====== Mandatory memory leak test ======
    // Test: Deleting base class pointers to Dog/Cat should call correct destructors and not leak memory
    std::cout << "[Memory Leak Test]" << std::endl;
    const Animal* j = new Dog(); // Dog allocated as Animal pointer
    const Animal* i = new Cat(); // Cat allocated as Animal pointer
    delete j; // Should call Dog's destructor
    delete i; // Should call Cat's destructor

    // ====== Array test: Polymorphism and mass deletion ======
    // Test: Array of Animal pointers, half Dog, half Cat. Calls makeSound() and deletes all.
    std::cout << "\n[Polymorphism Array Test]" << std::endl;
    const int SIZE = 4;
    Animal* animals[SIZE];
    for (int k = 0; k < SIZE / 2; ++k)
        animals[k] = new Dog(); // Fill first half with Dog
    for (int k = SIZE / 2; k < SIZE; ++k)
        animals[k] = new Cat(); // Fill second half with Cat
    for (int k = 0; k < SIZE; ++k)
        animals[k]->makeSound(); // Polymorphic call
    for (int k = 0; k < SIZE; ++k)
        delete animals[k]; // Clean up memory

    // ====== Deep copy test ======
    // Test: Copy Dog, change idea in original, check that copy is unchanged (deep copy)
    std::cout << "\n[Deep Copy Test]" << std::endl;
    Dog dog1;
    dog1.setIdea(0, "Play fetch"); // Set first idea
    dog1.setIdea(1, "Dig holes");  // Set second idea
    Dog dog2 = dog1;                // Copy dog1 to dog2
    dog1.setIdea(0, "Guard the house"); // Change original's first idea
    std::cout << "dog1's first idea: " << dog1.getIdea(0) << std::endl; // Should print "Guard the house"
    std::cout << "dog2's first idea: " << dog2.getIdea(0) << std::endl; // Should print "Play fetch"
    std::cout << "dog2's second idea: " << dog2.getIdea(1) << std::endl; // Should print "Dig holes"

    return 0;
}

