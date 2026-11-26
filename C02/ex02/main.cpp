#include "Fixed.hpp"
#include <iostream>

int main(void) {
	{
		std::cout << "===== subject test =====" << std::endl;
		Fixed a;
		Fixed const b(Fixed(5.05f) * Fixed(2));

		std::cout << a << std::endl;
		std::cout << ++a << std::endl;
		std::cout << a << std::endl;
		std::cout << a++ << std::endl;
		std::cout << a << std::endl;
		std::cout << b << std::endl;
		std::cout << Fixed::max(a, b) << std::endl;
	}
	{
		std::cout << "===== my tests =====" << std::endl;
		Fixed x(10);
		Fixed y(2.5f);
		Fixed z(-3);
		Fixed const cx(1);
		Fixed const cy(2);

		std::cout << "x = " << x << ", y = " << y << ", z = " << z << std::endl;

		std::cout << std::boolalpha;
		std::cout << "--- comparison ---" << std::endl;
		std::cout << "x > y:  " << (x > y) << "   y > x:  " << (y > x) << std::endl;
		std::cout << "x < y:  " << (x < y) << "  y < x:  " << (y < x) << std::endl;
		std::cout << "x >= x: " << (x >= x) << "   y >= x: " << (y >= x) << std::endl;
		std::cout << "y <= x: " << (y <= x) << "   x <= y: " << (x <= y) << std::endl;
		std::cout << "x == x: " << (x == x) << "   x == y: " << (x == y) << std::endl;
		std::cout << "x != y: " << (x != y) << "   x != x: " << (x != x) << std::endl;

		std::cout << "--- arithmetic ---" << std::endl;
		Fixed sum = x + y;
		Fixed diff = x - y;
		Fixed prod = x * y;
		Fixed quot = x / y;
		Fixed negProd = z * y;
		Fixed negQuot = z / y;
		std::cout << "x + y = " << sum << std::endl;
		std::cout << "x - y = " << diff << std::endl;
		std::cout << "x * y = " << prod << std::endl;
		std::cout << "x / y = " << quot << std::endl;
		std::cout << "z * y = " << negProd << std::endl;
		std::cout << "z / y = " << negQuot << std::endl;

		std::cout << "--- increment / decrement ---" << std::endl;
		Fixed old = z--;
		std::cout << "z--  returned " << old << ", z is now " << z << std::endl;
		--z;
		std::cout << "--z  z is now " << z << std::endl;

		std::cout << "--- min / max ---" << std::endl;
		std::cout << "min(x, y)   = " << Fixed::min(x, y) << std::endl;
		std::cout << "max(x, z)   = " << Fixed::max(x, z) << std::endl;
		std::cout << "min(cx, cy) = " << Fixed::min(cx, cy) << " (const)" << std::endl;
		std::cout << "max(cx, cy) = " << Fixed::max(cx, cy) << " (const)" << std::endl;
		Fixed::min(x, y) = Fixed(7);
		std::cout << "after min(x, y) = 7, y = " << y << std::endl;
		Fixed::max(x, y) = Fixed(20);
		std::cout << "after max(x, y) = 20, x = " << x << std::endl;
	}
	return 0;
}
