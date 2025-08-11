/*
** EPITECH PROJECT, 2025
** Plane
** File description:
** Plane
*/

#include "Plane.hpp"
#include <string>
#include <stdexcept>
#include <cmath>

Plane::Plane(const libconfig::Setting &plane): APrimitive(plane) {
    checkMustHave(plane, mustHaveProperties);
    checkAllowed(plane, allowedProperties);

    // Get tilt vector (x,z)
    if (plane.exists("tilt")) {
        const libconfig::Setting &tiltSetting = plane["tilt"];
        if (tiltSetting.isArray() && tiltSetting.getLength() == 2) {
            _tilt.x = tiltSetting[0];
            _tilt.y = tiltSetting[1];
        } else {
            throw std::runtime_error("Invalid tilt format: expected array of 2 floats [x,z]");
        }
    }

    _position = static_cast<float>(lookup<int>(plane, "position"));

    _tilt.normalize();
}

float Plane::getDistance(const Vec3 &point) const {
    return _tilt.x * point.x + _tilt.y * point.z + _position;
}

extern "C" IPrimitive *create(const libconfig::Setting &setting) {
    return new Plane(setting);
}