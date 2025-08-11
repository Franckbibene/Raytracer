#include "Raymarcher.hpp"
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <limits>
#include "APrimitive.hpp"
#include <algorithm>

Raymarcher::Raymarcher()
{
}

Raymarcher::~Raymarcher()
{
}

void Raymarcher::setImage(Image *image)
{
    _image = image;
    if (_image) {
        _width = _image->getWidth();
        _height = _image->getHeight();
    }
}

void Raymarcher::checkArgs(const int ac, const char **av)
{
    if (ac != 2 || !av[1]) {
        throw std::invalid_argument("[Raymarcher] Invalid arguments");
    }
}

void Raymarcher::setCamera(Camera *camera)
{
    _camera = camera;
}

void Raymarcher::setLights(Lights *lights)
{
    _lights = lights;
}

void Raymarcher::setPrimitives(Primitives *primitives)
{
    _primitives = primitives;
}


std::array<uint8_t, 3> Raymarcher::getColor(const Vec3 &p) {
    std::array<uint8_t, 3> color = {255, 255, 255};
    float minDist = std::numeric_limits<float>::max();
                
    for (const auto &primitive : _primitives->getPrimitives()) {
        float dist = primitive->getDistance(p);
        if (dist < minDist) {
            minDist = dist;
            color[0] = primitive->getR();
            color[1] = primitive->getG();
            color[2] = primitive->getB();
        }
    }
    return color;
}


void Raymarcher::computeShadow(const Vec3 &rayStart, const Vec3 &lightDir, const float &maxDist, float &shadow) {
    float shadowDist = 0.0f;

    while (shadowDist < maxDist) {
        float minDist = std::numeric_limits<float>::infinity();
        for (const auto& primitive : _primitives->getPrimitives()) {
            float dist = primitive->getDistance(rayStart + lightDir * shadowDist);
            minDist = std::min(minDist, dist);
        }

        if (minDist < 0.001f) {
            shadow = 0.0f;
            break;
        }

        shadowDist += minDist;
        if (shadowDist > maxDist)
            break;
    }
}


bool Raymarcher::isHitting(const std::function<float(float, float, float)> &sdf, Vec3 &p, const Vec3 &rayDir) {
    bool hit = false;
    float totalDist = 0.0f;

    for (int step = 0; step < 128; ++step) {
        float dist = sdf(p.x, p.y, p.z);
        if (dist < 0.5f) {
            hit = true;
            break;
        }
        if (totalDist > 1000.0f)
            break;
        p += rayDir * dist;
        totalDist += dist;
    }
    return hit;
}


void Raymarcher::drawImage(const std::function<float(float, float, float)>& sdf)
{
    if (!_image)
        throw std::runtime_error("[Raymarcher] Image not set");
    if (!_camera)
        throw std::runtime_error("[Raymarcher] Camera not set");
    if (!_lights)
        throw std::runtime_error("[Raymarcher] Lights not set");
    if (!_primitives)
        throw std::runtime_error("[Raymarcher] Primitives not set");

    Vec3 camPos(_camera->getX(), _camera->getY(), _camera->getZ());
    float fov = _camera->getFieldOfView();

    float aspect = static_cast<float>(_width) / _height;
    float scale = std::tan(fov * 0.5f * M_PI / 180.0f);

    auto getNormal = [&](const Vec3 &p) {
        const float eps = 1e-3f;
        float dx = sdf(p.x + eps, p.y, p.z) - sdf(p.x - eps, p.y, p.z);
        float dy = sdf(p.x, p.y + eps, p.z) - sdf(p.x, p.y - eps, p.z);
        float dz = sdf(p.x, p.y, p.z + eps) - sdf(p.x, p.y, p.z - eps);
        Vec3 n(dx, dy, dz);
        return Ray::normalize(n);
    };

    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            Vec3 p = camPos;

            float px = (2 * (x + 0.5f) / (float)_width - 1) * aspect * scale;
            float py = (1 - 2 * (y + 0.5f) / (float)_height) * scale;
            Vec3 rayDir(px, 1.f, py);
            rayDir.normalize();

            if (isHitting(sdf, p, rayDir)) {
                Vec3 normal = getNormal(p);
                std::array<uint8_t, 3> color = getColor(p);

                // Calculate lighting
                float ambientLight = 0.0f;
                float diffuseLight = 0.0f;
                
                for (const auto& light : _lights->getLights()) {
                    Vec3 lightDir;
                    float shadow = 1.0f;
                    Vec3 shadowRayStart = p + normal * 0.001f;

                    if (light->getType() == ILight::Type::POINT) {
                        Vec3 lightPos = light->getPosition();
                        lightDir = lightPos - p;
                        float lightDist = Ray::length(lightDir);
                        lightDir = lightDir / lightDist;

                        computeShadow(p, lightDir, lightDist, shadow);
                    } else if (light->getType() == ILight::Type::DIRECTIONAL) {
                        Vec3 startPos = light->getPosition();
                        Vec3 direction = light->getDirection();
                        lightDir = Ray::reverse(Ray::normalize(direction));

                        computeShadow(p, lightDir, MAX_SHADOW_DIST, shadow);
                    }

                    // Calculate light contribution
                    float diffuseFactor = std::max(0.0f, Ray::dot(normal, lightDir));
                    diffuseLight += diffuseFactor * shadow;
                    ambientLight += 0.2f;
                }

                // Apply lighting to color
                float finalLight = ambientLight + diffuseLight;
                finalLight = std::min(1.0f, finalLight);

                uint8_t r_light = static_cast<uint8_t>(color[0] * finalLight);
                uint8_t g_light = static_cast<uint8_t>(color[1] * finalLight);
                uint8_t b_light = static_cast<uint8_t>(color[2] * finalLight);
                
                _image->setPixel(x, y, r_light, g_light, b_light);
            } else {
                _image->setPixel(x, y, 0, 0, 0);
            }
        }
    }
}

void Raymarcher::saveImage()
{
    if (!_image)
        throw std::runtime_error("[Raymarcher] Image not set");
    _image->saveImage("output.ppm");
}
