/*
** EPITECH PROJECT, 2025
** Raymarcher
** File description:
** Raymarcher
*/

#ifndef RAYMARCHER_HPP_
#define RAYMARCHER_HPP_

#include <array>
#include "Image.hpp"
#include <functional>
#include <Vec3.hpp>
#include "Camera.hpp"
#include "Lights.hpp"
#include "Primitives.hpp"
#include "Ray.hpp"

class Raymarcher : public ASetting {
    public:
        constexpr static float MAX_SHADOW_DIST = 1000.0f;
        class InvalidArgument : public std::exception {
            public:
                const char *what() const noexcept override;
        };

        class MissingFileException : public std::exception {
            public:
                const char* what() const noexcept override;
        };

        class InvalidFileException : public std::exception {
            public:
                const char* what() const noexcept override;
        };
        Raymarcher();
        ~Raymarcher();

        void checkArgs(const int ac, const char **av);
        void drawImage(const std::function<float(float, float, float)>& sdf);
        void saveImage();
        void setImage(Image *image);
        void setCamera(Camera *camera);
        void setLights(Lights *lights);
        void setPrimitives(Primitives *primitives);

        std::array<uint8_t, 3> getColor(const Vec3 &p);
        void computeShadow(const Vec3 &rayStart, const Vec3 &lightDir, const float &maxDist, float &shadow);
        bool isHitting(const std::function<float(float, float, float)> &sdf, Vec3 &p, const Vec3 &rayDir);

        constexpr static std::array<const char *, 4> mustHaveProperties = {
            "camera", "lights", "primitives", "image"
        };
    protected:
    private:
        Image *_image = nullptr;
        int _width = 0;
        int _height = 0;
        Camera *_camera = nullptr;
        Lights *_lights = nullptr;
        Primitives *_primitives = nullptr;
};

#endif /* !RAYMARCHER_HPP_ */
