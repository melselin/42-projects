#ifndef FRAGTRAP_HPP
#define FRAGTRAP_HPP

#include "ClapTrap.hpp"

class FragTrap : public ClapTrap {
public:
	// Constructors & Destructor
	FragTrap();						// Default constructor
	FragTrap(const std::string& name);			// Constructor with parameter
	FragTrap(const FragTrap& other);			// Copy constructor
	FragTrap& operator=(const FragTrap& other);		// Copy assignment operator
	~FragTrap();						// Destructor

	// Member functions
	void attack(const std::string& target);			// Override
	void highFivesGuys(void);
};

#endif

