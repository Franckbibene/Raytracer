/*
** EPITECH PROJECT, 2025
** Directional
** File description:
** Directional
*/

#include "Directional.hpp"

Directional::Directional(const libconfig::Setting &directional) {
    checkMustHave(directional, mustHaveProperties);
    checkAllowed(directional, allowedProperties);
    
    _startPos = Vec3(directional, "startX", "startY", "startZ");
    _direction = Vec3(directional, "directionX", "directionY", "directionZ");

    if (directional.exists("r"))
        _radius = lookup<int>(directional, "r");
}

extern "C" ILight *create(const libconfig::Setting &setting) {
    return new Directional(setting);
}