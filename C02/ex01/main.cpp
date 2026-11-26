#include "Fixed.hpp"
#include <iostream>

int main(void) {
	{
		Fixed a;
		Fixed const b(10);
		Fixed const c(42.42f);
		Fixed const d(b);

		a = Fixed(1234.4321f);

		std::cout << "a is " << a << std::endl;
		std::cout << "b is " << b << std::endl;
		std::cout << "c is " << c << std::endl;
		std::cout << "d is " << d << std::endl;

		std::cout << "a is " << a.toInt() << " as integer" << std::endl;
		std::cout << "b is " << b.toInt() << " as integer" << std::endl;
		std::cout << "c is " << c.toInt() << " as integer" << std::endl;
		std::cout << "d is " << d.toInt() << " as integer" << std::endl;
	}
	{
		std::cout << "===== my tests: negative and fractional values =====" << std::endl;
		Fixed const e(-7);
		Fixed const f(-2.75f);
		Fixed const g(0.5f);

		std::cout << "e is " << e << ", toFloat " << e.toFloat() << ", toInt " << e.toInt() << std::endl;
		std::cout << "f is " << f << ", toFloat " << f.toFloat() << ", toInt " << f.toInt() << std::endl;
		std::cout << "g is " << g << ", toFloat " << g.toFloat() << ", toInt " << g.toInt() << std::endl;
	}
	return 0;
}
