/*
** EPITECH PROJECT, 2025
** Directional
** File description:
** Directional
*/

#pragma once

#include "ILight.hpp"
#include "ASetting.hpp"

class Directional : public ILight, public ASetting {
    public:
        Directional(const libconfig::Setting &directional);
        ~Directional() = default;

        constexpr static std::array<const char *, 6> mustHaveProperties = {
            "startX", "startY", "startZ", "directionX", "directionY", "directionZ"
        };
        constexpr static std::array<const char *, 7> allowedProperties = {
            "startX", "startY", "startZ", "directionX", "directionY", "directionZ", "r"
        };

        Type getType() const override { return Type::DIRECTIONAL; }
        Vec3 getPosition() const override { return Vec3(_startPos.x, _startPos.y, _startPos.z); }
        float getIntensity() const override { return 1.0f; }
        Vec3 getDirection() const override { return _direction; }

    private:
        Vec3 _startPos;
        Vec3 _direction;
        int _radius = 1;
};
