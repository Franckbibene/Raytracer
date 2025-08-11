/*
** EPITECH PROJECT, 2025
** Sphere
** File description:
** Sphere
*/

#pragma once

#include "APrimitive.hpp"
#include <libconfig.h++>
#include "Ray.hpp"
#include "Vec3.hpp"

class Sphere : public APrimitive {
    public:
        Sphere(const libconfig::Setting &sphere);
        ~Sphere() = default;

        constexpr static std::array<const char *, 4> mustHaveProperties = {
            "x", "y", "z", "r"
        };
        constexpr static std::array<const char *, 5> allowedProperties = {
            "x", "y", "z", "r", "color"
        };

        float getDistance(const Vec3 &point) const override;

    private:
        Vec3 _pos;
        int _radius;
};