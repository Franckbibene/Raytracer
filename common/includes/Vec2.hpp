#pragma once

#include <cmath>

class Vec2 {
    public:
        Vec2();
        Vec2(float x, float y);
        Vec2(const Vec2 &other);
        ~Vec2() = default;

        Vec2 operator+(const Vec2 &other) const;
        Vec2 operator-(const Vec2 &other) const;
        Vec2 operator*(const float &scalar) const;
        Vec2 operator/(const float &scalar) const;
        Vec2 operator=(const Vec2 &other);

        // Methods
        void normalize();

        float x, y;
};
