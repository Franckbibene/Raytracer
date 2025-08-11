#include "Torus.hpp"

Torus::Torus(const libconfig::Setting &torus) : APrimitive(torus) {
    checkMustHave(torus, mustHaveProperties);
    checkAllowed(torus, allowedProperties);

    libconfig::Setting &posSetting = torus["pos"];
    checkMustHave(posSetting, posMustHaveProperties);
    // checkAllowed(posSetting, posAllowedProperties);

    _pos = Vec3(posSetting);
    _radius = lookup<int>(torus, "r");
    _tubeRadius = lookup<int>(torus, "tube_r");
}


float Torus::getDistance(const Vec3 &point) const {
    return .0f;
}