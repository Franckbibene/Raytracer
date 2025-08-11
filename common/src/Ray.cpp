#include "Ray.hpp"


int8_t Ray::sign(const float &value) {
    if (value < 0)
        return -1;
    if (value > 0)
        return 1;
    return 0;
}


float Ray::length(const Vec3 &v) {
    return std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}


float Ray::length(const Vec2 &v) {
    return std::sqrt(v.x * v.x + v.y * v.y);
}


float Ray::length(const float &x, const float &y) {
    return std::sqrt(x * x + y * y);
}


float Ray::length(const float &x, const float &y, const float &z) {
    return std::sqrt(x * x + y * y + z * z);
}


Vec2 Ray::normalize(const Vec2 &v) {
    float length = Ray::length(v);
    return Vec2(v.x / length, v.y / length);
}


Vec3 Ray::normalize(const Vec3 &v) {
    float length = Ray::length(v);
    return Vec3(v.x / length, v.y / length, v.z / length);
}


float Ray::dot(const Vec3 &v, const Vec3 &u) {
    return v.x * u.x + v.y * u.y + v.z * u.z;
}


float Ray::dot(const Vec2 &v, const Vec2 &u) {
    return v.x * u.x + v.y * u.y;
}


float Ray::dot2(const Vec3 &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}


float Ray::dot2(const Vec2 &v) {
    return v.x * v.x + v.y * v.y;
}


Vec3 Ray::cross(const Vec3 &v, const Vec3 &u) {
    return Vec3(v.y * u.z - v.z * u.y, v.z * u.x - v.x * u.z, v.x * u.y - v.y * u.x);
}


float Ray::distance(const Vec3 &v, const Vec3 &u) {
    return std::sqrt(dot2(v - u));
}


float Ray::distance(const Vec2 &v, const Vec2 &u) {
    return std::sqrt(dot2(v - u));
}


float Ray::distance(const float &x, const float &y) {
    return std::sqrt(x * x + y * y);
}



float Ray::distance(const float &x, const float &y, const float &z) {
    return std::sqrt(x * x + y * y + z * z);
}


Vec2 Ray::reverse(const Vec2 &v) {
    return Vec2(-v.x, -v.y);
}


Vec3 Ray::reverse(const Vec3 &v) {
    return Vec3(-v.x, -v.y, -v.z);
}