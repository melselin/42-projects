#include "Dog.hpp"
#include "Cat.hpp"
#include "Brain.hpp"

int main() {
    // ====== Abstract class test: Cannot instantiate AAnimal ======
    // Test: Uncommenting the next line should cause a compile error (AAnimal is abstract)
    // const AAnimal* test = new AAnimal();

    // ====== Basic polymorphism test ======
    // Test: Dog and Cat as AAnimal pointers, calling makeSound()
    std::cout << "[Polymorphism Test]" << std::endl;
    const AAnimal* dog1 = new Dog(); // Dog as abstract pointer
    const AAnimal* cat1 = new Cat(); // Cat as abstract pointer
    std::cout << dog1->getType() << std::endl; // Should print "Dog"
    dog1->makeSound(); // Should print Dog's sound
    std::cout << cat1->getType() << std::endl; // Should print "Cat"
    cat1->makeSound(); // Should print Cat's sound
    delete cat1; // Clean up memory
    delete dog1;

    // ====== Array test: Polymorphism and mass deletion ======
    // Test: Array of AAnimal pointers, half Dog, half Cat. Calls makeSound() and deletes all.
    std::cout << "\n[Polymorphism Array Test]" << std::endl;
    const int SIZE = 4;
    AAnimal* animals[SIZE];
    for (int k = 0; k < SIZE / 2; ++k)
        animals[k] = new Dog(); // Fill first half with Dog
    for (int k = SIZE / 2; k < SIZE; ++k)
        animals[k] = new Cat(); // Fill second half with Cat
    for (int k = 0; k < SIZE; ++k)
        animals[k]->makeSound(); // Polymorphic call
    for (int k = 0; k < SIZE; ++k)
        delete animals[k]; // Clean up memory

    return 0;
}
