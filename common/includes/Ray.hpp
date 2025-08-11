#pragma once

#include "Vec3.hpp"
#include "Vec2.hpp"

namespace Ray {
    int8_t sign(const float &value);
    float length(const Vec3 &v);
    float length(const Vec2 &v);
    float length(const float &x, const float &y);
    float length(const float &x, const float &y, const float &z);
    Vec2 normalize(const Vec2 &v);
    Vec3 normalize(const Vec3 &v);
    float dot(const Vec3 &v, const Vec3 &u);
    float dot(const Vec2 &v, const Vec2 &u);
    float dot2(const Vec3 &v);
    float dot2(const Vec2 &v);
    Vec3 cross(const Vec3 &v, const Vec3 &u);
    float distance(const Vec3 &v, const Vec3 &u);
    float distance(const Vec2 &v, const Vec2 &u);
    float distance(const float &x, const float &y);
    float distance(const float &x, const float &y, const float &z);
    Vec2 reverse(const Vec2 &v);
    Vec3 reverse(const Vec3 &v);
};