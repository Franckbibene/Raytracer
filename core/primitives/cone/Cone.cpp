#include "Cone.hpp"
#include <cmath>

Cone::Cone(const libconfig::Setting &cone): APrimitive(cone) {
    checkMustHave(cone, mustHaveProperties);
    checkAllowed(cone, allowedProperties);

    _pos = Vec3(cone);
    float angleDegrees = lookup<float>(cone, "angle");
    _angle = angleDegrees * M_PI / 180.0f;
    _radius = lookup<int>(cone, "radius");
}


float Cone::getDistance(const Vec3 &point) const {
    Vec3 q = point - _pos;
    float r = Ray::length(q.x, q.z);
    return std::max(0.0f, q.y * std::cos(_angle) - r * std::sin(_angle)) * _radius + (r - _radius);
}


extern "C" IPrimitive *create(const libconfig::Setting &setting) {
    return new Cone(setting);
}
