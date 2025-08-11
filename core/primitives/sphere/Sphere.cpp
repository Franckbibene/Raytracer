#include "Sphere.hpp"

Sphere::Sphere(const libconfig::Setting &sphere): APrimitive(sphere) {
    checkMustHave(sphere, mustHaveProperties);
    checkAllowed(sphere, allowedProperties);

    _pos = Vec3(sphere);

    _radius = lookup<int>(sphere, "r");
}


float Sphere::getDistance(const Vec3 &point) const {
    return Ray::distance(_pos, point) - _radius;
}


extern "C" IPrimitive *create(const libconfig::Setting &setting) {
    return new Sphere(setting);
}