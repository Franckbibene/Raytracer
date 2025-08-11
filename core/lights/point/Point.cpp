/*
** EPITECH PROJECT, 2025
** Ambient
** File description:
** Ambient
*/

#include "Point.hpp"

Point::Point(const libconfig::Setting &point) {
    checkMustHave(point, mustHaveProperties);
    checkAllowed(point, allowedProperties);

    _pos = Vec3(point);
    _diffuse = lookup<float>(point, "diffuse");
    _ambient = lookup<float>(point, "ambient");
}

extern "C" ILight *create(const libconfig::Setting &setting) {
    return new Point(setting);
}