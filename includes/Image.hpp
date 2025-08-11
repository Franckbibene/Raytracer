/*
** EPITECH PROJECT, 2025
** Imgae
** File description:
** Image
*/

#pragma once // Corrected include guard syntax

#include <SFML/Graphics.hpp>
#include <libconfig.h++>
#include "ASetting.hpp"
#include <string>
#include <iostream>
#include <stdexcept> // Include for std::exception

class Image : public ASetting {
    public:
        Image(const libconfig::Setting &image);
        ~Image();

        constexpr static std::array<const char *, 2> mustHaveProperties = {
            "width", "height"
        };


        constexpr static std::array<const char *, 6> allowedProperties = {
            "width", "height", "r", "g", "b", "a"
        };

        int getWidth() const;
        int getHeight() const;
        const sf::Image &getImage() const;
        const sf::Texture &getTexture() const;
        const sf::Sprite &getSprite() const;

        void setWidth(int width);
        void setHeight(int height);
        void setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b);
        void setImage(const sf::Image &image);
        void setTexture(const sf::Texture &texture);
        void setSprite(const sf::Sprite &sprite);

        void drawImage();

        void saveImage(const std::string& filename) const;

    protected:
    private:
        int _width;
        int _height;
        sf::Image _image;
        sf::Texture _texture;
        sf::Sprite _sprite;

        uint8_t _r = 0;
        uint8_t _g = 0;
        uint8_t _b = 0;
        uint8_t _a = 255;

        // Exceptions
        class FileSaveException : public std::exception {
            public:
                FileSaveException(const std::string& filename);
                const char* what() const noexcept override;
            private:
                std::string _message;
        };

        class InvalidImageException : public std::exception {
            public:
                const char *what() const noexcept override;
        };
        class InvalidPixelException : public std::exception {
            public:
                const char *what() const noexcept override;
        };
        class InvalidColorException : public std::exception {
            public:
                const char *what() const noexcept override;
        };
};
