#include "FragTrap.hpp"

#include "FragTrap.hpp"

// Default constructor
FragTrap::FragTrap() : ClapTrap() {
	_hitPoints = 100;
	_energyPoints = 100;
	_attackDamage = 30;
	std::cout << "FragTrap " << _name << " default constructed!\n";
}

// Constructor
FragTrap::FragTrap(const std::string& name) : ClapTrap(name) {
	_hitPoints = 100;
	_energyPoints = 100;
	_attackDamage = 30;
	std::cout << "FragTrap " << _name << " constructed!\n";
}

// Copy constructor
FragTrap::FragTrap(const FragTrap& other) : ClapTrap(other) {
	std::cout << "FragTrap " << _name << " copy constructed!\n";
}

// Assignment operator
FragTrap& FragTrap::operator=(const FragTrap& other) {
	if (this != &other) {
		ClapTrap::operator=(other);
	}
	std::cout << "FragTrap " << _name << " assigned!\n";
	return *this;
}

// Destructor
FragTrap::~FragTrap() {
	std::cout << "FragTrap " << _name << " destructed!\n";
}

void FragTrap::attack(const std::string& target) {
	if (_energyPoints == 0 || _hitPoints == 0) {
		std::cout << "FragTrap " << _name << " has no energy or is already dead. Can't attack.\n";
		return;
	}
	_energyPoints--;
	std::cout << "FragTrap " << _name << " launches a mighty attack on " << target
	          << ", dealing " << _attackDamage << " points of damage!\n";
}

void FragTrap::highFivesGuys() {
	std::cout << "FragTrap " << _name << " says: High five, guys! ✋😄\n";
}

