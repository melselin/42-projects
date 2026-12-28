#ifndef CLAPTRAP_HPP
#define CLAPTRAP_HPP

#include <iostream>
#include <string>

class ClapTrap {
private:
	std::string		_name;
	unsigned int		_hitPoints;
	unsigned int		_energyPoints;
	unsigned int		_attackDamage;

public:
	// Constructors & Destructor
	ClapTrap();						// default constructor
	ClapTrap(const std::string& name);			// Constructor with parameter
	ClapTrap(const ClapTrap& other);			// Copy constructor
	ClapTrap& operator=(const ClapTrap& other);		// Copy assignment operator
	~ClapTrap();						// Destructor

	// Member functions
	void attack(const std::string& target);
	void takeDamage(unsigned int amount);
	void beRepaired(unsigned int amount);
	// getter & setter
	unsigned int getHitPoints() const;
	unsigned int getEnergyPoints() const;
	unsigned int getAttackDamage() const;

};

#endif

