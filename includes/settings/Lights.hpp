/*
** EPITECH PROJECT, 2025
** Raytracer [WSL: Debian]
** File description:
** Lights
*/

#pragma once

#include "ASetting.hpp"
#include <memory>
#include "ILight.hpp"
#include <vector>

class Lights : public ASetting {
    public:
        Lights(const libconfig::Setting &lights);
        ~Lights();

        constexpr static std::array<const char *, 0> mustHaveProperties = {
        };
        constexpr static std::array<const char *, 2> allowedProperties = {
            "point", "directional"
        };
    
        std::vector<std::unique_ptr<ILight>> &getLights() {
            return _lights;
        }
        Vec3 getPosition() const {
            if (_lights.empty())
                throw std::runtime_error("No lights available");
            return _lights[0]->getPosition();
        }
    private:
        std::vector<std::unique_ptr<ILight>> _lights = {};
};

