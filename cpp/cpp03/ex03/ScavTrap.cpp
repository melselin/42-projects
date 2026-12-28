#include "ScavTrap.hpp"
#include <iostream>

#include "ScavTrap.hpp"

// Default constructor
ScavTrap::ScavTrap() : ClapTrap() {
	_hitPoints = 100;
	_energyPoints = 50;
	_attackDamage = 20;
	std::cout << "ScavTrap " << _name << " default constructed!\n";
}

// Constructor
ScavTrap::ScavTrap(const std::string& name) : ClapTrap(name) {
	_hitPoints = 100;
	_energyPoints = 50;
	_attackDamage = 20;
	std::cout << "ScavTrap " << _name << " constructed!\n";
}

// Copy constructor
ScavTrap::ScavTrap(const ScavTrap& other) : ClapTrap(other) {
	std::cout << "ScavTrap " << _name << " copy constructed!\n";
}

// Assignment operator
ScavTrap& ScavTrap::operator=(const ScavTrap& other) {
	if (this != &other) {
		ClapTrap::operator=(other);
	}
	std::cout << "ScavTrap " << _name << " assigned!\n";
	return *this;
}

// Destructor
ScavTrap::~ScavTrap() {
	std::cout << "ScavTrap " << _name << " destructed!\n";
}

void ScavTrap::guardGate() {
	std::cout << "ScavTrap " << _name << " has entered Gate Keeper mode!\n";
}

void ScavTrap::attack(const std::string& target) {
	if (_energyPoints > 0 && _hitPoints > 0) {
		_energyPoints--;
		std::cout << "ScavTrap " << _name << " fiercely attacks " << target
		          << ", causing " << _attackDamage << " points of damage!\n";
	}
	else
		std::cout << "ScavTrap " << _name << " can't attack (no energy or dead)\n";
}

