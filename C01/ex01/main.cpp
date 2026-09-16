#include "Zombie.hpp"
#include <iostream>

int main() {
	Zombie *horde;
	int n;
	int i;

	n = 5;
	horde = zombieHorde(n, "Walker");
	i = 0;
	while (i < n) {
		horde[i].announce();
		i++;
	}
	delete[] horde;

	horde = zombieHorde(0, "Nobody");
	if (horde == NULL)
		std::cout << "zombieHorde(0) returned NULL" << std::endl;
	return 0;
}
