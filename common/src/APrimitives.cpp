/*
** EPITECH PROJECT, 2025
** Raytracer [WSL: Debian]
** File description:
** APrimitives
*/

#include "APrimitive.hpp"


APrimitive::APrimitive(const libconfig::Setting &setting)
{
    if (setting.exists("color")) {
        std::array<u_int8_t, 3> defaultColor{255, 255, 255};
        getPrimitiveColor(setting, defaultColor);

        _r = defaultColor[0];
        _g = defaultColor[1];
        _b = defaultColor[2];
    }
}


void APrimitive::getPrimitiveColor(const libconfig::Setting &parent, std::array<u_int8_t, 3> &defaultColor)
{
    const libconfig::Setting &color = parent["color"];

    checkMustHave(color, colorMustHaveProperties);
    checkAllowed(color, colorAllowedProperties);

    if (color.exists("r"))
        defaultColor[0] = lookup<int>(color, "r");
    if (color.exists("g"))
        defaultColor[1] = lookup<int>(color, "g");
    if (color.exists("b"))
        defaultColor[2] = lookup<int>(color, "b");
}
