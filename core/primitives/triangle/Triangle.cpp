#include "Triangle.hpp"
#include <algorithm>


Triangle::Triangle(const libconfig::Setting &triangle): APrimitive(triangle) {
    checkMustHave(triangle, mustHaveProperties);
    checkAllowed(triangle, allowedProperties);

    _a = Vec3(triangle, "aX", "aY", "aZ");
    _b = Vec3(triangle, "bX", "bY", "bZ");
    _c = Vec3(triangle, "cX", "cY", "cZ");
}


float Triangle::getDistance(const Vec3 &point) const {
    (void)point;
    return 0.0f;
}


extern "C" IPrimitive *create(const libconfig::Setting &setting) {
    return new Triangle(setting);
}