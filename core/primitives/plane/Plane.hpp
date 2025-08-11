/*
** EPITECH PROJECT, 2025
** Plane
** File description:
** Plane
*/

#pragma once

#include "APrimitive.hpp"
#include <array>
#include <libconfig.h++>
#include "Ray.hpp"
#include "Vec2.hpp"
#include <string>

class Plane : public APrimitive {
    public:
        Plane(const libconfig::Setting &plane);
        ~Plane() = default;

        constexpr static std::array<const char *, 1> mustHaveProperties = {
            "position"
        };
        constexpr static std::array<const char *, 3> allowedProperties = {
            "tilt", "position", "color"
        };

        float getDistance(const Vec3 &point) const override;

    private:
        Vec2 _tilt = Vec2();  // x,z tilt vector
        float _position;  // offset from origin in tilt direction
};