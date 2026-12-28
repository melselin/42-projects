#include "ClapTrap.hpp"
#include <iostream>

int main(void)
{
    std::cout << "🤖 Creating ClapTraps..." << std::endl;
    ClapTrap clappy("Clappy");
    ClapTrap trappy("Trappy");

    std::cout << "\n⚔️  Battle begins!\n" << std::endl;

    // Clappy attacks Trappy
    clappy.attack("Trappy");
    trappy.takeDamage(clappy.getAttackDamage());

    // Trappy counterattacks Clappy
    std::cout << "\n🛡️ Counter attack!\n" << std::endl;
    trappy.attack("Clappy");
    clappy.takeDamage(trappy.getAttackDamage());

    // Healing
    std::cout << "\n❤️ Healing time\n" << std::endl;
    clappy.beRepaired(5);
    trappy.beRepaired(2);

    // Energy drain test
    std::cout << "\n🔋 Energy drain test\n" << std::endl;
    for (int i = 0; i < 10; ++i)
        clappy.attack("somebody-that-i-used-to-know");

    // Out of energy
    std::cout << "\n😴 Out of energy test\n" << std::endl;
    clappy.attack("Nothing");
    clappy.beRepaired(3);

    // Print final stats
    std::cout << "\n📊 Final stats:\n";
    std::cout << "Clappy - HP: " << clappy.getHitPoints()
              << ", Energy: " << clappy.getEnergyPoints()
              << ", Attack: " << clappy.getAttackDamage() << std::endl;
    std::cout << "Trappy - HP: " << trappy.getHitPoints()
              << ", Energy: " << trappy.getEnergyPoints()
              << ", Attack: " << trappy.getAttackDamage() << std::endl;

    std::cout << "\n🧹 End of simulation\n" << std::endl;
    return 0;
}

