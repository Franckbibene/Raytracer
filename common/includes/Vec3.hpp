#pragma once

#include <cmath>
#include <algorithm>
#include <cstdint>
#include "ASetting.hpp"

class Vec3: public ASetting {
    public:
        // Constructors
        Vec3();
        Vec3(float x, float y, float z);
        Vec3(int x, int y, int z);
        Vec3(const Vec3 &other);
        Vec3(const libconfig::Setting &setting);
        Vec3(const libconfig::Setting &setting, const std::string &keyX, const std::string &keyY, const std::string &keyZ);
        ~Vec3() = default;

        // Operators
        Vec3 operator+(const Vec3 &other) const;
        Vec3 operator-(const Vec3 &other) const;
        Vec3 operator*(const float &scalar) const;
        Vec3 operator/(const float &scalar) const;
        Vec3 operator=(const Vec3 &other);
        Vec3 operator+=(const Vec3 &other);

        // Methods
        void normalize();

        // Attributes
        float x, y, z;
};