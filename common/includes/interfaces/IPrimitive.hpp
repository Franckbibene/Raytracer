/*
** EPITECH PROJECT, 2025
** IPrimitive
** File description:
** IPrimitive
*/

#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>
#include <memory>
#include <algorithm>
#include <cstdint>
#include <array>
#include <libconfig.h++>
#include "Vec3.hpp"
#include "Vec2.hpp"
#include <span>

class IPrimitive {
    public:
        virtual ~IPrimitive() = default;

        virtual void getPrimitiveColor(const libconfig::Setting &parent, std::array<u_int8_t, 3> &defaultColor) = 0;
        virtual float getDistance(const Vec3 &point) const = 0;

        virtual uint8_t getR() const = 0;
        virtual uint8_t getG() const = 0;
        virtual uint8_t getB() const = 0;
};
