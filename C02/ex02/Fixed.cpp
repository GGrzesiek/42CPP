#include "Fixed.hpp"
#include <cmath>

// ---------------------------------------------------------- canonical form

Fixed::Fixed() : _value(0) {
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const int n) : _value(n * (1 << _fractionalBits)) {
	std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(const float f) : _value(roundf(f * (1 << _fractionalBits))) {
	std::cout << "Float constructor called" << std::endl;
}

Fixed::Fixed(const Fixed &other) {
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed &Fixed::operator=(const Fixed &other) {
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &other)
		_value = other._value;
	return *this;
}

Fixed::~Fixed() {
	std::cout << "Destructor called" << std::endl;
}

// ---------------------------------------------------------- raw / conversions

int Fixed::getRawBits(void) const {
	return _value;
}

void Fixed::setRawBits(int const raw) {
	_value = raw;
}

float Fixed::toFloat(void) const {
	return (float)_value / (1 << _fractionalBits);
}

int Fixed::toInt(void) const {
	return _value / (1 << _fractionalBits);
}

// ---------------------------------------------------------- comparison

bool Fixed::operator>(const Fixed &other) const {
	return _value > other._value;
}

bool Fixed::operator<(const Fixed &other) const {
	return _value < other._value;
}

bool Fixed::operator>=(const Fixed &other) const {
	return _value >= other._value;
}

bool Fixed::operator<=(const Fixed &other) const {
	return _value <= other._value;
}

bool Fixed::operator==(const Fixed &other) const {
	return _value == other._value;
}

bool Fixed::operator!=(const Fixed &other) const {
	return _value != other._value;
}

// ---------------------------------------------------------- arithmetic

Fixed Fixed::operator+(const Fixed &other) const {
	Fixed result;

	result.setRawBits(_value + other._value);
	return result;
}

Fixed Fixed::operator-(const Fixed &other) const {
	Fixed result;

	result.setRawBits(_value - other._value);
	return result;
}

Fixed Fixed::operator*(const Fixed &other) const {
	Fixed result;
	long product;

	product = (long)_value * other._value;
	result.setRawBits(product / (1 << _fractionalBits));
	return result;
}

Fixed Fixed::operator/(const Fixed &other) const {
	Fixed result;
	long scaled;

	scaled = (long)_value * (1 << _fractionalBits);
	result.setRawBits(scaled / other._value);
	return result;
}

// ---------------------------------------------------------- increment / decrement

Fixed &Fixed::operator++() {
	_value++;
	return *this;
}

Fixed Fixed::operator++(int) {
	Fixed old(*this);

	_value++;
	return old;
}

Fixed &Fixed::operator--() {
	_value--;
	return *this;
}

Fixed Fixed::operator--(int) {
	Fixed old(*this);

	_value--;
	return old;
}

// ---------------------------------------------------------- min / max

Fixed &Fixed::min(Fixed &a, Fixed &b) {
	if (a < b)
		return a;
	return b;
}

const Fixed &Fixed::min(const Fixed &a, const Fixed &b) {
	if (a < b)
		return a;
	return b;
}

Fixed &Fixed::max(Fixed &a, Fixed &b) {
	if (a > b)
		return a;
	return b;
}

const Fixed &Fixed::max(const Fixed &a, const Fixed &b) {
	if (a > b)
		return a;
	return b;
}

// ---------------------------------------------------------- output

std::ostream &operator<<(std::ostream &out, const Fixed &fixed) {
	out << fixed.toFloat();
	return out;
}
