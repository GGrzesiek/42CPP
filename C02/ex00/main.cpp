#include "Fixed.hpp"
#include <iostream>

int main(void) {
	{
		Fixed a;
		Fixed b(a);
		Fixed c;

		c = b;
		std::cout << a.getRawBits() << std::endl;
		std::cout << b.getRawBits() << std::endl;
		std::cout << c.getRawBits() << std::endl;
	}
	{
		std::cout << "===== my tests: setRawBits, copy and assignment keep the value =====" << std::endl;
		Fixed a;
		int raw;

		a.setRawBits(42);
		Fixed b(a);
		Fixed c;
		c = a;
		raw = a.getRawBits();
		std::cout << "a after setRawBits(42): " << raw << std::endl;
		raw = b.getRawBits();
		std::cout << "b, a copy of a:         " << raw << std::endl;
		raw = c.getRawBits();
		std::cout << "c, assigned from a:     " << raw << std::endl;
	}
	return 0;
}
