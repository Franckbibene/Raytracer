#include "Vec3.hpp"


// Constructors
Vec3::Vec3() : x(0), y(0), z(0) {}


Vec3::Vec3(float x, float y, float z) : x(x), y(y), z(z) {}


Vec3::Vec3(int x, int y, int z) : x(static_cast<float>(x)), y(static_cast<float>(y)), z(static_cast<float>(z)) {}


Vec3::Vec3(const Vec3 &other) : x(other.x), y(other.y), z(other.z) {}

Vec3::Vec3(const libconfig::Setting &setting):
    x(static_cast<float>(lookup<int>(setting, "x"))),
    y(static_cast<float>(lookup<int>(setting, "y"))),
    z(static_cast<float>(lookup<int>(setting, "z")))
{}


Vec3::Vec3(const libconfig::Setting &setting, const std::string &keyX, const std::string &keyY, const std::string &keyZ):
    x(static_cast<float>(lookup<int>(setting, keyX))),
    y(static_cast<float>(lookup<int>(setting, keyY))),
    z(static_cast<float>(lookup<int>(setting, keyZ)))
{}


// Operators
Vec3 Vec3::operator+(const Vec3 &other) const {
    return Vec3(x + other.x, y + other.y, z + other.z);
}


Vec3 Vec3::operator-(const Vec3 &other) const {
    return Vec3(x - other.x, y - other.y, z - other.z);
}


Vec3 Vec3::operator*(const float &scalar) const {
    return Vec3(x * scalar, y * scalar, z * scalar);
}


Vec3 Vec3::operator/(const float &scalar) const {
    return Vec3(x / scalar, y / scalar, z / scalar);
}


Vec3 Vec3::operator=(const Vec3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
}


Vec3 Vec3::operator+=(const Vec3 &other) {
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}


void Vec3::normalize() {
    float length = std::sqrt(x * x + y * y + z * z);
    x /= length;
    y /= length;
    z /= length;
}
