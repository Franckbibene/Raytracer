#pragma once

#include "APrimitive.hpp"
#include "Ray.hpp"
#include "Vec3.hpp"
#include "Vec2.hpp"

class Cone : public APrimitive {
    public:
        Cone(const libconfig::Setting &cone);
        ~Cone() = default;

        constexpr static std::array<const char *, 5> mustHaveProperties = {
            "x", "y", "z", "angle", "radius"
        };
        constexpr static std::array<const char *, 6> allowedProperties = {
            "x", "y", "z", "angle", "radius", "color"
        };

        float getDistance(const Vec3 &point) const override;

    private:
        Vec3 _pos;
        float _angle;
        int _radius;
};
