#include "ScavTrap.hpp"
#include "FragTrap.hpp"
#include <iostream>

int main() {
	std::cout << "===== construction chaining: ClapTrap first, then FragTrap =====" << std::endl;
	{
		FragTrap frag("Fraggy");

		std::cout << "===== FragTrap actions =====" << std::endl;
		frag.attack("a skag");
		frag.takeDamage(40);
		frag.beRepaired(15);
		frag.highFivesGuys();
		std::cout << "===== destruction chaining: FragTrap first, then ClapTrap =====" << std::endl;
	}

	std::cout << "===== all three side by side =====" << std::endl;
	{
		ClapTrap clap("Clappy");
		ScavTrap scav("Serena");
		FragTrap frag("Fraggy");

		clap.attack("a target");
		scav.attack("a target");
		frag.attack("a target");
		scav.guardGate();
		frag.highFivesGuys();
		std::cout << "===== reverse destruction order =====" << std::endl;
	}

	std::cout << "===== FragTrap energy runs out after 100 actions =====" << std::endl;
	{
		FragTrap tired("Tired");
		int i = 0;

		while (i < 100) {
			tired.beRepaired(1);
			i++;
		}
		tired.attack("the air");
		tired.highFivesGuys();
	}

	std::cout << "===== FragTrap destroyed =====" << std::endl;
	{
		FragTrap weak("Weak");

		weak.takeDamage(100);
		weak.attack("anyone");
		weak.highFivesGuys();
	}

	std::cout << "===== copy and assignment =====" << std::endl;
	{
		FragTrap original("Original");

		original.takeDamage(30);
		FragTrap copy(original);
		FragTrap assigned;

		assigned = original;
		std::cout << "--- copy and assigned both start with the original's 70 HP ---" << std::endl;
		std::cout << "copy:     ";
		copy.takeDamage(10);
		std::cout << "assigned: ";
		assigned.takeDamage(20);
		std::cout << "original: ";
		original.takeDamage(1);
		assigned.highFivesGuys();
	}

	std::cout << "===== deleting through a ClapTrap pointer =====" << std::endl;
	{
		ClapTrap *ptr = new FragTrap("Pointer");

		delete ptr;
	}
	return 0;
}
