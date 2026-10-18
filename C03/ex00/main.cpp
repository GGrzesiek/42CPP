#include "ClapTrap.hpp"
#include <iostream>

int main() {
	std::cout << "===== basic actions =====" << std::endl;
	ClapTrap clap("Clappy");

	clap.attack("a training dummy");
	clap.takeDamage(3);
	clap.beRepaired(2);

	std::cout << "===== energy runs out =====" << std::endl;
	ClapTrap tired("Tired");
	int i = 0;
	while (i < 10) {
		tired.attack("the air");
		i++;
	}
	tired.attack("the air");
	tired.beRepaired(5);

	std::cout << "===== hit points run out =====" << std::endl;
	ClapTrap weak("Weak");
	weak.takeDamage(7);
	weak.takeDamage(100);
	weak.takeDamage(1);
	weak.attack("anyone");
	weak.beRepaired(5);

	std::cout << "===== copy and assignment =====" << std::endl;
	ClapTrap copy(clap);
	ClapTrap assigned;
	assigned = weak;
	copy.attack("the copy's target");
	assigned.attack("nothing");

	std::cout << "===== end of main =====" << std::endl;
	return 0;
}
