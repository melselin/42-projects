#include "Fixed.hpp"
#include <cmath>

// Orthodox Canonical Form
Fixed::Fixed() : _rawBits(0) {}
Fixed::Fixed(const int value) {
    _rawBits = value << _fractionalBits;
}
Fixed::Fixed(const float value) {
    _rawBits = roundf(value * (1 << _fractionalBits));
}
Fixed::Fixed(const Fixed& other) {
    *this = other;
}
Fixed& Fixed::operator=(const Fixed& other) {
    if (this != &other)
        this->_rawBits = other.getRawBits();
    return *this;
}
Fixed::~Fixed() {}

int Fixed::getRawBits(void) const {
    return this->_rawBits;
}
void Fixed::setRawBits(int const raw) {
    this->_rawBits = raw;
}
float Fixed::toFloat(void) const {
    return static_cast<float>(_rawBits) / (1 << _fractionalBits);
}
int Fixed::toInt(void) const {
    return _rawBits >> _fractionalBits;
}

// Comparison
bool Fixed::operator>(const Fixed& other) const {
    return this->_rawBits > other._rawBits;
}
bool Fixed::operator<(const Fixed& other) const {
    return this->_rawBits < other._rawBits;
}
bool Fixed::operator>=(const Fixed& other) const {
    return this->_rawBits >= other._rawBits;
}
bool Fixed::operator<=(const Fixed& other) const {
    return this->_rawBits <= other._rawBits;
}
bool Fixed::operator==(const Fixed& other) const {
    return this->_rawBits == other._rawBits;
}
bool Fixed::operator!=(const Fixed& other) const {
    return this->_rawBits != other._rawBits;
}

// Arithmetic
Fixed Fixed::operator+(const Fixed& other) const {
    return Fixed(this->toFloat() + other.toFloat());
}
Fixed Fixed::operator-(const Fixed& other) const {
    return Fixed(this->toFloat() - other.toFloat());
}
Fixed Fixed::operator*(const Fixed& other) const {
    return Fixed(this->toFloat() * other.toFloat());
}
Fixed Fixed::operator/(const Fixed& other) const {
    return Fixed(this->toFloat() / other.toFloat());
}

// Increment/Decrement
Fixed& Fixed::operator++() {
    this->_rawBits++;
    return *this;
}
Fixed Fixed::operator++(int) {
    Fixed temp(*this);
    this->_rawBits++;
    return temp;
}
Fixed& Fixed::operator--() {
    this->_rawBits--;
    return *this;
}
Fixed Fixed::operator--(int) {
    Fixed temp(*this);
    this->_rawBits--;
    return temp;
}

// Min / Max
Fixed& Fixed::min(Fixed& a, Fixed& b) {
    return (a < b) ? a : b;
}
const Fixed& Fixed::min(const Fixed& a, const Fixed& b) {
    return (a < b) ? a : b;
}
Fixed& Fixed::max(Fixed& a, Fixed& b) {
    return (a > b) ? a : b;
}
const Fixed& Fixed::max(const Fixed& a, const Fixed& b) {
    return (a > b) ? a : b;
}

// Output stream overload
std::ostream& operator<<(std::ostream& os, const Fixed& fixed) {
    os << fixed.toFloat();
    return os;
}
