#include "Zombie.hpp"
#include <iostream>

int main() {
	Zombie *heapZombie;

	std::cout << "--- stack zombie (dies at the end of randomChump) ---" << std::endl;
	randomChump("Stacky");

	std::cout << "--- heap zombie (lives until delete) ---" << std::endl;
	heapZombie = newZombie("Heapy");
	heapZombie->announce();
	std::cout << "Heapy is still alive here" << std::endl;
	delete heapZombie;

	std::cout << "--- local zombie in main (dies when main returns) ---" << std::endl;
	Zombie mainZombie("Foo");
	mainZombie.announce();
	return 0;
}
