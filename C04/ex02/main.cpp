#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include <iostream>

int main() {
	std::cout << "===== subject test (everything works as before) =====" << std::endl;
	{
		const Animal *j = new Dog();
		const Animal *i = new Cat();

		std::cout << j->getType() << " " << std::endl;
		std::cout << i->getType() << " " << std::endl;
		i->makeSound();
		j->makeSound();
		delete j;
		delete i;
	}

	std::cout << "===== array of animals: half dogs, half cats =====" << std::endl;
	{
		const int size = 4;
		Animal *animals[size];
		int i;

		i = 0;
		while (i < size) {
			if (i < size / 2)
				animals[i] = new Dog();
			else
				animals[i] = new Cat();
			i++;
		}
		i = 0;
		while (i < size) {
			std::cout << animals[i]->getType() << ": ";
			animals[i]->makeSound();
			i++;
		}
		i = 0;
		while (i < size) {
			delete animals[i];
			i++;
		}
	}

	std::cout << "===== deep copy still works =====" << std::endl;
	{
		Dog original;

		original.getBrain()->setIdea(0, "chase the cat");
		Dog copy(original);
		original.getBrain()->setIdea(0, "eat the homework");

		std::cout << "original idea 0: " << original.getBrain()->getIdea(0) << std::endl;
		std::cout << "copy idea 0:     " << copy.getBrain()->getIdea(0) << std::endl;
		std::cout << "same brain? " << (original.getBrain() == copy.getBrain() ? "yes (SHALLOW!)" : "no (deep copy)") << std::endl;
	}

	std::cout << "===== deep copy (assignment operator) still works =====" << std::endl;
	{
		Cat a;
		Cat b;

		a.getBrain()->setIdea(42, "sleep on the keyboard");
		b = a;
		a.getBrain()->setIdea(42, "knock the glass off the table");

		std::cout << "a idea 42: " << a.getBrain()->getIdea(42) << std::endl;
		std::cout << "b idea 42: " << b.getBrain()->getIdea(42) << std::endl;
		std::cout << "same brain? " << (a.getBrain() == b.getBrain() ? "yes (SHALLOW!)" : "no (deep copy)") << std::endl;
	}

	std::cout << "===== references to the abstract base are fine =====" << std::endl;
	{
		Cat cat;
		const Animal &ref = cat;

		ref.makeSound();
	}
	return 0;
}
