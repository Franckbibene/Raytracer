/*
** EPITECH PROJECT, 2025
** ILight
** File description:
** ILight
*/

#pragma once

#include <SFML/Graphics.hpp>
#include "Vec3.hpp"
#include <libconfig.h++>

class ILight {
    public:
        virtual ~ILight() = default;

        enum class Type {
            POINT,
            DIRECTIONAL,
        };

        virtual Vec3 getPosition() const = 0;
        virtual Type getType() const = 0;
        virtual float getIntensity() const = 0;
        virtual Vec3 getDirection() const = 0;
};
