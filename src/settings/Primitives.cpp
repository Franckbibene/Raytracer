#include "Primitives.hpp"
#include "PrimitiveFactory.hpp"

Primitives::Primitives(const libconfig::Setting &primitives) {
    checkMustHave(primitives, mustHaveProperties);
    checkAllowed(primitives, allowedProperties);

    if (primitives.exists("spheres"))
        loadBuiltInLibrary<IPrimitive>("libprimitive_sphere", primitives["spheres"], _primitives);
    if (primitives.exists("planes"))
        loadBuiltInLibrary<IPrimitive>("libprimitive_plane", primitives["planes"], _primitives);
    if (primitives.exists("triangles"))
        loadBuiltInLibrary<IPrimitive>("libprimitive_triangle", primitives["triangles"], _primitives);
    if (primitives.exists("cones"))
        loadBuiltInLibrary<IPrimitive>("libprimitive_cone", primitives["cones"], _primitives);
}
