#include "DiamondTrap.hpp"
#include <iostream>

int main() {
	// Test 1: DiamondTrap creation - Multiple inheritance with virtual base
	// Inheritance hierarchy: DiamondTrap : public FragTrap, public ScavTrap
	//                       FragTrap : virtual public ClapTrap
	//                       ScavTrap : virtual public ClapTrap
	// Result: DiamondTrap has ONE ClapTrap base, virtual inheritance prevents duplication
	std::cout << "💎 ----- Creating DiamondTrap ----- 💎\n";
	DiamondTrap dt("Diamondy");  // DiamondTrap inherits from FragTrap + ScavTrap + ClapTrap (virtual)

	// Test 2: Name shadowing demonstration
	std::cout << "\n🔍 Who am I?\n";
	dt.whoAmI();  // DiamondTrap::whoAmI() - Shows both DiamondTrap name and ClapTrap name

	// Test 3: Function resolution - attack() comes from ScavTrap
	std::cout << "\n⚔️ Attack test:\n";
	dt.attack("Evil Enemy");  // ScavTrap::attack() (Derived Class)

	// Test 4: Inherited functions from ClapTrap (through virtual inheritance)
	std::cout << "\n💥 Taking damage:\n";
	dt.takeDamage(20);  // ClapTrap::takeDamage() (Base Class)

	std::cout << "\n💉 Repairing:\n";
	dt.beRepaired(15);  // ClapTrap::beRepaired() (Base Class)

	// Test 5: Multiple parent capabilities - DiamondTrap can use both parent's special functions
	std::cout << "\n🎉 Special abilities:\n";
	dt.highFivesGuys();		// FragTrap::highFivesGuys() (Parent Class)
	dt.guardGate();			// ScavTrap::guardGate() (Parent Class)
	
	// Test 6: Copy constructor with multiple inheritance
	std::cout << "\n📊 Testing copy constructor:\n";
	DiamondTrap dt2(dt);  // dt2: Copy constructor calls all parent copy constructors
	dt2.whoAmI();  // Verify both names are copied correctly

	// Test 7: Destructor chaining with multiple inheritance
	// Inheritance Hierarchy:
	//
	//          ClapTrap (Virtual Base)
	//    FragTrap                 ScavTrap  
	//          DiamondTrap (Multiple Derived)
	//
	// Destruction order (LIFO): dt2 → dt (reverse construction order)
	// dt2: "Diamondy" (DiamondTrap: FragTrap + ScavTrap → ClapTrap virtual)  💎🛡️💥🔹
	// dt:  "Diamondy" (DiamondTrap: FragTrap + ScavTrap → ClapTrap virtual)  💎🛡️💥🔹
	//
	// Expected destructor output for each DiamondTrap object:
	// DiamondTrap Diamondy destructed (Most Derived)           💎 ← DiamondTrap destructor
	// ScavTrap Diamondy_clap_name destructed (Parent 1)       🛡️ ← ScavTrap destructor  
	// FragTrap Diamondy_clap_name destructed (Parent 2)       💥 ← FragTrap destructor
	// ClapTrap Diamondy_clap_name destructed (Virtual Base)   🔹 ← ClapTrap destructor (called once per object)
	//
	// Virtual inheritance ensures ClapTrap destructor is called only once per object,
	// not twice (which would happen with normal multiple inheritance)
	std::cout << "\n🧹 ----- End of simulation (destructors called) ----- 🧹\n";
	return 0;
}

