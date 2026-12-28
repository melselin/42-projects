#ifndef SCAVTRAP_HPP
#define SCAVTRAP_HPP

#include "ClapTrap.hpp"

class ScavTrap : public ClapTrap {
public:
	// Constructors & Destructor
	ScavTrap();						// Default constructor
	ScavTrap(const std::string& name);			// Constructor with parameter
	ScavTrap(const ScavTrap& other);			// Copy constructor
	ScavTrap& operator=(const ScavTrap& other);		// Copy assignment operator
	~ScavTrap();						// Destructor

	// Member functions
	void attack(const std::string& target);			// Override
	void guardGate();
};

#endif

