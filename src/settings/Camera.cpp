/*
** EPITECH PROJECT, 2025
** Camera
** File description:
** Camera
*/

#include "Camera.hpp"


Camera::Camera(const libconfig::Setting &camera) {
    checkMustHave(camera, mustHaveProperties);
    checkAllowed(camera, allowedProperties);

    const libconfig::Setting &cam_resolution = camera["resolution"];
    const libconfig::Setting &cam_position = camera["position"];
    const libconfig::Setting &cam_rotation = camera["rotation"];

    _width = lookup<int>(cam_resolution, "width");
    _height = lookup<int>(cam_resolution, "height");

    _position = Vec3(cam_position);
    _rotation = Vec3(cam_rotation);

    _fieldOfView = lookup<float>(camera, "fieldOfView");
}


std::tuple<int, int, float> Camera::getCameraProperties() const
{
    return CameraProperties;
}


void Camera::setCameraProperties(int width, int height, float fov)
{
    CameraProperties = std::make_tuple(width, height, fov);
}

int Camera::getWidth() const
{
    return _width;
}

int Camera::getHeight() const
{
    return _height;
}

int Camera::getX() const
{
    return _position.x;
}

int Camera::getY() const
{
    return _position.y;
}

int Camera::getZ() const
{
    return _position.z;
}

float Camera::getFieldOfView() const
{
    return _fieldOfView;
}


const char *Camera::InvalidCameraException::what() const noexcept
{
    return "Invalid camera configuration";
}

Camera::MissingCameraPropertyException::MissingCameraPropertyException(const std::string &property)
    : _property(property) {}

const char *Camera::MissingCameraPropertyException::what() const noexcept
{
    return ("Missing camera property: " + _property).c_str();
}