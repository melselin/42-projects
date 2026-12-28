#include "DiamondTrap.hpp"
#include <iostream>

#include "DiamondTrap.hpp"

// Constructor
DiamondTrap::DiamondTrap(const std::string& name)
	: ClapTrap(name + "_clap_name"), FragTrap(), ScavTrap(), _name(name) {
	_hitPoints = FragTrap::_hitPoints;		// FragTrap hit points (100)
	_energyPoints = ScavTrap::_energyPoints;	// ScavTrap energy points (50)
	_attackDamage = FragTrap::_attackDamage;	// FragTrap attack damage (30)

	std::cout << "DiamondTrap " << _name << " constructed!\n";
}

// Copy constructor
DiamondTrap::DiamondTrap(const DiamondTrap& other)
	: ClapTrap(other), FragTrap(other), ScavTrap(other), _name(other._name) {
	std::cout << "DiamondTrap " << _name << " copy constructed!\n";
}

// Assignment operator
DiamondTrap& DiamondTrap::operator=(const DiamondTrap& other) {
	if (this != &other) {
		ClapTrap::operator=(other);
		_name = other._name;
	}
	std::cout << "DiamondTrap " << _name << " assigned!\n";
	return *this;
}

// Destructor
DiamondTrap::~DiamondTrap() {
	std::cout << "DiamondTrap " << _name << " destructed!\n";
}

void DiamondTrap::attack(const std::string& target) {
	// Use ScavTrap's attack
	ScavTrap::attack(target);
}

void DiamondTrap::whoAmI() {
	std::cout << "DiamondTrap name: " << _name << std::endl;
	std::cout << "ClapTrap name: " << ClapTrap::_name << std::endl;
}

std::string DiamondTrap::getName() const {
	return _name;
}

