#include "ScavTrap.hpp"

#include "ScavTrap.hpp"

// Default constructor
ScavTrap::ScavTrap() : ClapTrap() {
	_hitPoints = 100;
	_energyPoints = 50;
	_attackDamage = 20;
	std::cout << "🛡️ ScavTrap " << _name << " default constructed (Derived Class)!\n";
}

// Constructor
ScavTrap::ScavTrap(const std::string& name) : ClapTrap(name) {
	_hitPoints = 100;
	_energyPoints = 50;
	_attackDamage = 20;
	std::cout << "🛡️ ScavTrap " << _name << " constructed (Derived Class)!\n";
}

// Copy constructor
ScavTrap::ScavTrap(const ScavTrap& other) : ClapTrap(other) {
	std::cout << "🛡️ ScavTrap " << _name << " copy constructed (Derived Class)!\n";
}

// Assignment operator
ScavTrap& ScavTrap::operator=(const ScavTrap& other) {
	if (this != &other) {
		ClapTrap::operator=(other);
	}
	std::cout << "🛡️ ScavTrap " << _name << " assigned (Derived Class)!\n";
	return *this;
}

// Destructor
ScavTrap::~ScavTrap() {
	std::cout << "🛡️ ScavTrap " << _name << " destructed (Derived Class) 🔸\n";
}

void ScavTrap::attack(const std::string& target) {
	if (_energyPoints == 0 || _hitPoints == 0) {
		std::cout << "🛡️ ScavTrap " << _name
			<< " has no energy or is already dead. Can't attack (Derived Class).\n";
		return;
	}
	_energyPoints--;
	std::cout << "🛡️ ScavTrap " << _name << " fiercely attacks " << target
		<< ", causing " << _attackDamage << " points of damage! (Derived Class)\n";
}

void ScavTrap::guardGate() {
	std::cout << "🛡️ ScavTrap " << _name << " has entered Gate Keeper mode! (Derived Class)\n";
}
