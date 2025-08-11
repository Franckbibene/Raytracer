#pragma once

#include <memory>
#include <vector>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <cstdint>
#include "Camera.hpp"
#include "Lights.hpp"
#include "Primitives.hpp"
#include "Image.hpp"
#include "ASetting.hpp"

class Raytracer : public ASetting {
    public:
        Raytracer(const int ac, const char **av);
        ~Raytracer();

        void checkArgs(const int ac, const char **av);
        void drawImage();
        void saveImage();

        constexpr static std::array<const char *, 4> mustHaveProperties = {
            "camera", "lights", "primitives", "image"
        };
        constexpr static std::array<const char *, 4> allowedProperties = {
            "camera", "lights", "primitives", "image"
        };


    private:
        const std::string _outputFile;
        std::unique_ptr<Camera> _camera;
        std::unique_ptr<Lights> _lights;
        std::unique_ptr<Primitives> _primitives;
        sf::Image _image;


        // Exceptions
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

        class InvalidSceneException : public std::exception {
            public:
                const char* what() const noexcept override;
        };
};