#include "ScavTrap.hpp"
#include <iostream>

int main() {
	std::cout << "===== construction chaining: ClapTrap first, then ScavTrap =====" << std::endl;
	{
		ScavTrap serena("Serena");

		std::cout << "===== ScavTrap actions =====" << std::endl;
		serena.attack("an intruder");
		serena.takeDamage(30);
		serena.beRepaired(10);
		serena.guardGate();
		std::cout << "===== destruction chaining: ScavTrap first, then ClapTrap =====" << std::endl;
	}

	std::cout << "===== a plain ClapTrap still uses its own attack =====" << std::endl;
	{
		ClapTrap clap("Clappy");

		clap.attack("a dummy");
	}

	std::cout << "===== ScavTrap energy runs out after 50 actions =====" << std::endl;
	{
		ScavTrap tired("Tired");
		int i = 0;

		while (i < 50) {
			tired.beRepaired(1);
			i++;
		}
		tired.attack("the air");
	}

	std::cout << "===== ScavTrap destroyed =====" << std::endl;
	{
		ScavTrap weak("Weak");

		weak.takeDamage(150);
		weak.attack("anyone");
		weak.guardGate();
	}

	std::cout << "===== copy and assignment =====" << std::endl;
	{
		ScavTrap original("Original");
		ScavTrap copy(original);
		ScavTrap assigned;

		assigned = original;
		copy.attack("the copy's target");
		assigned.attack("the assigned target");
	}

	std::cout << "===== deleting through a ClapTrap pointer =====" << std::endl;
	{
		ClapTrap *ptr = new ScavTrap("Pointer");

		delete ptr;
	}
	return 0;
}
