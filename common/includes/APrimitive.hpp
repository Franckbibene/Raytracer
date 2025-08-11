/*
** EPITECH PROJECT, 2025
** Raytracer [WSL: Debian]
** File description:
** APrimitive
*/

#pragma once

#include "IPrimitive.hpp"
#include "ASetting.hpp"
#include "Vec2.hpp"
#include "Vec3.hpp"
#include <libconfig.h++>

class APrimitive : public virtual IPrimitive, public virtual ASetting {
    public:
        APrimitive(const libconfig::Setting &setting);
        ~APrimitive() = default;

        constexpr static std::array<const char *, 3> colorMustHaveProperties = {
            "r", "g", "b"
        };
        constexpr static std::array<const char *, 3> colorAllowedProperties = {
            "r", "g", "b"
        };

        constexpr static std::array<const char *, 3> posMustHaveProperties = {
            "x", "y", "z"
        };
        constexpr static std::array<const char *, 3> posAllowedProperties = {
            "x", "y", "z"
        };

        void getPrimitiveColor(const libconfig::Setting &parent, std::array<u_int8_t, 3> &defaultColor) override;
        float getDistance(const Vec3 &point) const override = 0;

        // Color getters
        uint8_t getR() const override { return _r; }
        uint8_t getG() const override { return _g; }
        uint8_t getB() const override { return _b; }
    
    protected:
        u_int8_t _r = 255;
        u_int8_t _g = 255;
        u_int8_t _b = 255;
};
