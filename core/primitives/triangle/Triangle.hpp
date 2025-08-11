/*
** EPITECH PROJECT, 2025
** Sphere
** File description:
** Sphere
*/

#pragma once

#include "APrimitive.hpp"
#include <libconfig.h++>
#include "Vec3.hpp"

class Triangle : public virtual APrimitive {
    public:
        Triangle(const libconfig::Setting &triangle);
        ~Triangle() = default;

        constexpr static std::array<const char *, 9> mustHaveProperties = {
            "aX", "aY", "aZ", "bX", "bY", "bZ", "cX", "cY", "cZ"
        };
        constexpr static std::array<const char *, 10> allowedProperties = {
            "aX", "aY", "aZ", "bX", "bY", "bZ", "cX", "cY", "cZ", "color"
        };
        float getDistance(const Vec3 &point) const override;

    private:
        Vec3 _a;
        Vec3 _b;
        Vec3 _c;
};