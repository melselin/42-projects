#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"


int main() {
    // ================= Mandatory Tests =================
    // Polymorphism demonstration: Animal pointer can point to Dog/Cat and call correct makeSound()
    const Animal* meta = new Animal(); // Base class pointer
    const Animal* j = new Dog();       // Derived class pointer
    const Animal* i = new Cat();       // Derived class pointer

    std::cout << j->getType() << " " << std::endl; // Should print "Dog"
    std::cout << i->getType() << " " << std::endl; // Should print "Cat"
    i->makeSound(); // Should print Cat's sound
    j->makeSound(); // Should print Dog's sound
    meta->makeSound(); // Should print Animal's sound

    delete meta; // Clean up memory
    delete j;
    delete i;

    // ================ Extra Tests ======================
    // WrongAnimal/WrongCat: Shows what happens if makeSound() is not virtual
    std::cout << "\nEXTRA TESTS (WrongAnimal)" << std::endl;
    const WrongAnimal* wmeta = new WrongAnimal(); // Base class pointer
    const WrongAnimal* wrongCat = new WrongCat(); // Derived class pointer

    std::cout << wrongCat->getType() << std::endl; // Should print "WrongCat"
    /*
      wrongCat is a WrongCat object,
      but its pointer type is WrongAnimal,
      so only WrongAnimal's sound is printed (no polymorphism)
    */
    wrongCat->makeSound();
    /*
      wmeta is a direct WrongAnimal object,
      so only WrongAnimal's sound is printed
    */
    wmeta->makeSound();

    delete wmeta; // Clean up memory
    delete wrongCat;

    return 0;
}

