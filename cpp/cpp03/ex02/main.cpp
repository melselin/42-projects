#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
#include "FragTrap.hpp"
#include <iostream>

int main() {
	// Test 1: Basic ClapTrap functionality (baseline test)
	// Pure ClapTrap object - Base class only
	std::cout << "🤖 ----- Creating ClapTrap ----- 🤖\n";
	ClapTrap ct("Clappy");  // ct: Pure ClapTrap (Base Class only)
	ct.attack("Target Dummy");    // ClapTrap::attack() (Base Class)
	ct.beRepaired(3);            // ClapTrap::beRepaired() (Base Class)
	ct.takeDamage(5);            // ClapTrap::takeDamage() (Base Class)

	// Test 2: ScavTrap functionality 
	// ScavTrap inherits from ClapTrap (ScavTrap : public ClapTrap)
	std::cout << "\n🛡️ ----- Creating ScavTrap ----- 🛡️\n";
	ScavTrap st("Scavy");        // st: ScavTrap (Derived) inherits from ClapTrap (Base)
	st.attack("Enemy");          // ScavTrap::attack() (Derived Class - Overridden)
	st.takeDamage(20);           // ClapTrap::takeDamage() (Inherited from Base Class)
	st.beRepaired(10);           // ClapTrap::beRepaired() (Inherited from Base Class)
	st.guardGate();              // ScavTrap::guardGate() (Derived Class - Unique function)

	// Test 3: FragTrap functionality
	// FragTrap inherits from ClapTrap (FragTrap : public ClapTrap)
	std::cout << "\n💥 ----- Creating FragTrap ----- 💥\n";
	FragTrap ft("Fraggy");       // ft: FragTrap (Derived) inherits from ClapTrap (Base)
	ft.attack("Villain");        // FragTrap::attack() (Derived Class - Overridden)
	ft.takeDamage(50);           // ClapTrap::takeDamage() (Inherited from Base Class)
	ft.beRepaired(30);           // ClapTrap::beRepaired() (Inherited from Base Class)
	ft.highFivesGuys();          // FragTrap::highFivesGuys() (Derived Class - Unique function)

	// Test 4: Orthodox Canonical Form (copy constructor + assignment operator)
	std::cout << "\n📊 ----- Testing copy constructors and assignment ----- 📊\n";
	ScavTrap st2(st);			// st2: ScavTrap (Derived from ClapTrap) - Copy constructor
	FragTrap ft2("Temp");		// ft2: FragTrap (Derived from ClapTrap) - Regular constructor
	ft2 = ft;				// ft2: Assignment operator (FragTrap inherits from ClapTrap)

	// Test 5: Destructor chaining (happens automatically at end of scope)
	// Inheritance Hierarchies:
	// ScavTrap (Derived) → ClapTrap (Base)
	// FragTrap (Derived) → ClapTrap (Base)
	// 
	// Destruction order (LIFO): ft2 → st2 → ft → st → ct
	// ft2: "Fraggy" (FragTrap derived from ClapTrap)  💥🔹
	// st2: "Scavy"  (ScavTrap derived from ClapTrap)  🛡️🔹  
	// ft:  "Fraggy" (FragTrap derived from ClapTrap)  💥🔹
	// st:  "Scavy"  (ScavTrap derived from ClapTrap)  🛡️🔹
	// ct:  "Clappy" (Pure ClapTrap - Base Class only)     🔹
	//
	// Expected destructor output:
	// FragTrap Fraggy destructed (Derived Class) 💥      ← ft2 (FragTrap part)
	// ClapTrap Fraggy destructed (Base Class) 🔹         ← ft2 (ClapTrap part)
	// ScavTrap Scavy destructed (Derived Class) 🛡️       ← st2 (ScavTrap part)  
	// ClapTrap Scavy destructed (Base Class) 🔹          ← st2 (ClapTrap part)
	// FragTrap Fraggy destructed (Derived Class) 💥      ← ft (FragTrap part)
	// ClapTrap Fraggy destructed (Base Class) 🔹         ← ft (ClapTrap part)  
	// ScavTrap Scavy destructed (Derived Class) 🛡️       ← st (ScavTrap part)
	// ClapTrap Scavy destructed (Base Class) 🔹          ← st (ClapTrap part)
	// ClapTrap Clappy destructed (Base Class) 🔹         ← ct (Pure ClapTrap)
	std::cout << "\n🧹 ----- End of simulation (destructors called) ----- 🧹\n";
	return 0;
}

