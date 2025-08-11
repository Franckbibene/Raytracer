/*
** EPITECH PROJECT, 2025
** Raytracer [WSL: Debian]
** File description:
** Primitives
*/

#pragma once

#include "ASetting.hpp"
#include "IPrimitive.hpp"
#include <vector>
#include <memory>
#include <dlfcn.h>

class Primitives : public ASetting {
    public:
        Primitives(const libconfig::Setting &primitives);
        ~Primitives() = default;

        constexpr static std::array<const char *, 0> mustHaveProperties = {
        };
        constexpr static std::array<const char *, 4> allowedProperties = {
            "spheres", "planes", "triangles", "cones"
        };

        std::vector<std::unique_ptr<IPrimitive>> &getPrimitives() {
            return _primitives;
        }

    private:
        std::vector<std::unique_ptr<IPrimitive>> _primitives = {};
};

