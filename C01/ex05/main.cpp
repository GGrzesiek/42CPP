#include "Harl.hpp"
#include <iostream>

int main() {
	Harl harl;

	harl.complain("DEBUG");
	harl.complain("INFO");
	harl.complain("WARNING");
	harl.complain("ERROR");

	std::cout << "--- unknown levels print nothing ---" << std::endl;
	harl.complain("debug");
	harl.complain("");
	harl.complain("CRITICAL");

	std::cout << "--- Harl complains a lot ---" << std::endl;
	harl.complain("ERROR");
	harl.complain("ERROR");
	harl.complain("DEBUG");
	return 0;
}
