/*
** EPITECH PROJECT, 2025
** Raytracer [WSL: Debian]
** File description:
** Lights
*/

#include "Lights.hpp"

Lights::Lights(const libconfig::Setting &lights) {
    checkMustHave(lights, mustHaveProperties);
    checkAllowed(lights, allowedProperties);

    if (lights.exists("point"))
        loadBuiltInLibrary<ILight>("liblight_point", lights["point"], _lights);
    if (lights.exists("directional"))
        loadBuiltInLibrary<ILight>("liblight_directional", lights["directional"], _lights);
}

Lights::~Lights()
{
}
