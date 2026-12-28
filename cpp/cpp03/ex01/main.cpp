#include "ClapTrap.hpp"
#include "ScavTrap.hpp"
#include <iostream>

int main(void) {
	// Test 1: Basic ClapTrap functionality (baseline test)
	// Pure ClapTrap object - Base class only
	std::cout << "🤖 ----- Creating ClapTrap ----- 🤖\n";
	ClapTrap ct("Clappy");  // ct: Pure ClapTrap (Base Class only)

	// Test basic inherited functions that ScavTrap will also use
	std::cout << "\n⚔️  Clappy attacks!\n";
	ct.attack("Target Dummy");  // ClapTrap::attack() (Base Class)

	std::cout << "\n💉 Clappy repairs itself!\n";
	ct.beRepaired(3);  // ClapTrap::beRepaired() (Base Class)

	std::cout << "\n💥 Clappy takes damage!\n";
	ct.takeDamage(5);  // ClapTrap::takeDamage() (Base Class)

	// Test 2: ScavTrap constructor chaining (CORE INHERITANCE TEST)
	// ScavTrap inherits from ClapTrap (ScavTrap : public ClapTrap)
	std::cout << "\n🛡️ ----- Creating ScavTrap ----- 🛡️\n";
	ScavTrap st("Serena");  // st: ScavTrap (Derived) inherits from ClapTrap (Base)

	// Test 3: Function override (attack() is overridden in ScavTrap)
	std::cout << "\n⚔️  Serena attacks!\n";
	st.attack("Target Dummy");  // ScavTrap::attack() (Derived Class - Overridden)

	// Test 4: Inherited functions work correctly
	std::cout << "\n💥 Serena takes damage!\n";
	st.takeDamage(40);  // ClapTrap::takeDamage() (Inherited from Base Class)

	std::cout << "\n💉 Serena repairs itself!\n";
	st.beRepaired(15);  // ClapTrap::beRepaired() (Inherited from Base Class)

	// Test 5: ScavTrap-specific functionality
	std::cout << "\n🛡️ Serena enters guard mode!\n";
	st.guardGate();  // ScavTrap::guardGate() (Derived Class - Unique function)

	// Test 6: Orthodox Canonical Form (copy constructor + assignment operator)
	std::cout << "\n📊 Testing copy constructor and assignment operator:\n";
	ScavTrap st2(st);		// st2: ScavTrap (Derived from ClapTrap) - Copy constructor
	ScavTrap st3("Temp");	// st3: ScavTrap (Derived from ClapTrap) - Regular constructor
	st3 = st;			// st3: Assignment operator (ScavTrap inherits from ClapTrap)

	// Test 7: Destructor chaining (happens automatically at end of scope)
	// Inheritance Hierarchy: ScavTrap (Derived) → ClapTrap (Base)
	// Destruction order (LIFO): st3 → st2 → st → ct
	// st3: "Serena" (ScavTrap derived from ClapTrap)  🔸🔹
	// st2: "Serena" (ScavTrap derived from ClapTrap)  🔸🔹  
	// st:  "Serena" (ScavTrap derived from ClapTrap)  🔸🔹
	// ct:  "Clappy" (Pure ClapTrap - Base Class only)     🔹
	//
	// Expected destructor output:
	// 🛡️ ScavTrap Serena destructed (Derived Class) 🔸    ← st3 (ScavTrap part)
	// ClapTrap Serena destructed (Base Class) 🔹         ← st3 (ClapTrap part)
	// 🛡️ ScavTrap Serena destructed (Derived Class) 🔸    ← st2 (ScavTrap part)  
	// ClapTrap Serena destructed (Base Class) 🔹         ← st2 (ClapTrap part)
	// 🛡️ ScavTrap Serena destructed (Derived Class) 🔸    ← st (ScavTrap part)
	// ClapTrap Serena destructed (Base Class) 🔹         ← st (ClapTrap part)  
	// ClapTrap Clappy destructed (Base Class) 🔹         ← ct (Pure ClapTrap)
	std::cout << "\n🧹 ----- End of simulation (destructors called) ----- 🧹\n";
	return 0;
}
