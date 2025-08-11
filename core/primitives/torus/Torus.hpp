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
#include "Vec2.hpp"

class Torus : public virtual APrimitive {
    public:
        Torus(const libconfig::Setting &torus);
        ~Torus() = default;

        constexpr static std::array<const char *, 5> mustHaveProperties = {
            "x", "y", "z", "r", "tube_r"
        };
        constexpr static std::array<const char *, 6> allowedProperties = {
            "x", "y", "z", "r", "tube_r", "color"
        };

        float getDistance(const Vec3 &point) const override;

    private:
        Vec3 _pos;
        int _radius;
        int _tubeRadius;
};