/*
** EPITECH PROJECT, 2025
** Raytracer
** File description:
** Point
*/

#pragma once

#include "ILight.hpp"
#include "ASetting.hpp"

class Point : public ILight, public ASetting {
    public:
        Point(const libconfig::Setting &point);
        ~Point() = default;

        constexpr static std::array<const char *, 5> mustHaveProperties = {
            "x", "y", "z", "ambient", "diffuse"
        };
        constexpr static std::array<const char *, 5> allowedProperties = {
            "x", "y", "z", "ambient", "diffuse"
        };

        Vec3 getPosition() const override { return Vec3(_pos.x, _pos.y, _pos.z); }
        Type getType() const override { return Type::POINT; }
        float getIntensity() const override { return _ambient + _diffuse; }
        Vec3 getDirection() const override { return Vec3(); }

    private:
        float _ambient;
        float _diffuse;
        Vec3 _pos;
};
