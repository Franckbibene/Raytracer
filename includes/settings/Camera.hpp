/*
** EPITECH PROJECT, 2025
** Camera
** File description:
** Camera
*/

#pragma once

#include <exception>
#include <tuple>
#include <cstdint>
#include <array>
#include <algorithm>
#include "ASetting.hpp"
#include "Vec3.hpp"

class Camera: public ASetting {
    public:
        Camera(const libconfig::Setting &camera);
        ~Camera() = default;

        std::tuple<int, int, float> getCameraProperties() const;
        void setCameraProperties(int, int, float);

        constexpr static std::array<const char *, 4> mustHaveProperties = {
            "resolution", "position", "rotation", "fieldOfView"
        };
        constexpr static std::array<const char *, 4> allowedProperties = {
            "resolution", "position", "rotation", "fieldOfView"
        };

        int getWidth() const;
        int getHeight() const;

        int getX() const;
        int getY() const;
        int getZ() const;

        float getFieldOfView() const;
    protected:
    private:
        std::tuple<int, int, float> CameraProperties;

        int _width;
        int _height;
        Vec3 _position = Vec3();
        Vec3 _rotation = Vec3();
        float _fieldOfView = 0.0f;


        // Exceptions
        class InvalidCameraException : public std::exception {
            public:
                const char *what() const noexcept override;
        };

        class MissingCameraPropertyException : public std::exception {
            public:
                MissingCameraPropertyException(const std::string &property);
                const char *what() const noexcept override;

            private:
                std::string _property;
        };
};