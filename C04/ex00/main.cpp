#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"
#include <iostream>

int main() {
	std::cout << "===== subject test =====" << std::endl;
	{
		const Animal *meta = new Animal();
		const Animal *j = new Dog();
		const Animal *i = new Cat();

		std::cout << j->getType() << " " << std::endl;
		std::cout << i->getType() << " " << std::endl;
		i->makeSound();
		j->makeSound();
		meta->makeSound();

		delete meta;
		delete j;
		delete i;
	}

	std::cout << "===== wrong animals: no virtual, so the base sound plays =====" << std::endl;
	{
		const WrongAnimal *meta = new WrongAnimal();
		const WrongAnimal *i = new WrongCat();

		std::cout << i->getType() << " " << std::endl;
		i->makeSound();
		meta->makeSound();

		delete meta;
		delete i;
	}

	std::cout << "===== WrongCat called directly (not through a pointer) =====" << std::endl;
	{
		WrongCat wrongCat;

		wrongCat.makeSound();
	}

	std::cout << "===== through references =====" << std::endl;
	{
		Dog dog;
		Cat cat;
		const Animal &a = dog;
		const Animal &b = cat;

		a.makeSound();
		b.makeSound();
	}

	std::cout << "===== copy and assignment =====" << std::endl;
	{
		Dog original;
		Dog copy(original);
		Cat cat1;
		Cat cat2;

		cat2 = cat1;
		std::cout << "copy type: " << copy.getType() << std::endl;
		std::cout << "cat2 type: " << cat2.getType() << std::endl;
		copy.makeSound();
		cat2.makeSound();
	}
	return 0;
}
