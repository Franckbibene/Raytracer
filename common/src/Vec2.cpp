#include "Vec2.hpp"


// Constructors
Vec2::Vec2() : x(0), y(0) {}


Vec2::Vec2(float x, float y) : x(x), y(y) {}


Vec2::Vec2(const Vec2 &other) : x(other.x), y(other.y) {}


// Operators
Vec2 Vec2::operator+(const Vec2 &other) const {
    return Vec2(x + other.x, y + other.y);
}


Vec2 Vec2::operator-(const Vec2 &other) const {
    return Vec2(x - other.x, y - other.y);
}


Vec2 Vec2::operator*(const float &scalar) const {
    return Vec2(x * scalar, y * scalar);
}


Vec2 Vec2::operator/(const float &scalar) const {
    return Vec2(x / scalar, y / scalar);
}


Vec2 Vec2::operator=(const Vec2 &other) {
    x = other.x;
    y = other.y;
    return *this;
}


// Methods
void Vec2::normalize() {
    float length = std::sqrt(x * x + y * y);
    x /= length;
    y /= length;
}