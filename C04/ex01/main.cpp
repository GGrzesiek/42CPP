#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include <iostream>

int main() {
	std::cout << "===== subject test =====" << std::endl;
	{
		const Animal *j = new Dog();
		const Animal *i = new Cat();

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
		std::cout << "--- sounds ---" << std::endl;
		i = 0;
		while (i < size) {
			std::cout << animals[i]->getType() << ": ";
			animals[i]->makeSound();
			i++;
		}
		std::cout << "--- deleting every animal as an Animal ---" << std::endl;
		i = 0;
		while (i < size) {
			delete animals[i];
			i++;
		}
	}

	std::cout << "===== deep copy (copy constructor) =====" << std::endl;
	{
		Dog original;

		original.getBrain()->setIdea(0, "chase the cat");
		Dog copy(original);
		original.getBrain()->setIdea(0, "eat the homework");

		std::cout << "original idea 0: " << original.getBrain()->getIdea(0) << std::endl;
		std::cout << "copy idea 0:     " << copy.getBrain()->getIdea(0) << std::endl;
		std::cout << "same brain? " << (original.getBrain() == copy.getBrain() ? "yes (SHALLOW!)" : "no (deep copy)") << std::endl;
	}

	std::cout << "===== deep copy (assignment operator) =====" << std::endl;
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

	std::cout << "===== a copy outlives its original =====" << std::endl;
	{
		Dog *first = new Dog();

		first->getBrain()->setIdea(1, "bury the bone");
		Dog second(*first);
		delete first;
		std::cout << "second still remembers: " << second.getBrain()->getIdea(1) << std::endl;
	}

	std::cout << "===== self-assignment =====" << std::endl;
	{
		Dog dog;
		Dog &same = dog;

		dog.getBrain()->setIdea(2, "still here");
		dog = same;
		std::cout << "idea after self-assignment: " << dog.getBrain()->getIdea(2) << std::endl;
	}
	return 0;
}
