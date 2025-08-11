/*
** EPITECH PROJECT, 2025
** Image
** File description:
** Image
*/

#include "Image.hpp"
#include <fstream>
#include <stdexcept>
#include <cstring>
#include <string>

Image::~Image()
{
}

Image::Image(const libconfig::Setting &image)
{
    checkMustHave(image, mustHaveProperties);
    checkAllowed(image, allowedProperties);

    _width = lookup<int>(image, "width");
    _height = lookup<int>(image, "height");


    if (image.exists("r"))
        _r = lookup<int>(image, "r");
    if (image.exists("g"))
        _g = lookup<int>(image, "g");
    if (image.exists("b"))
        _b = lookup<int>(image, "b");
    if (image.exists("a"))
        _a = lookup<int>(image, "a");

    _image.create(_width, _height, sf::Color(_r, _g, _b, _a));
}


int Image::getWidth() const {
    return _width;
}

int Image::getHeight() const {
    return _height;
}

void Image::setWidth(int width) {
    _width = width;
}

void Image::setHeight(int height) {
    _height = height;
}

void Image::setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b)
{
    if (x >= 0 && x < _width && y >= 0 && y < _height) {
        _image.setPixel(x, y, sf::Color(r, g, b));
    }
}

void Image::saveImage(const std::string& filename) const
{
    std::ofstream ppmFile(filename);
    if (!ppmFile.is_open()) {
        throw FileSaveException(filename); // Use custom exception
    }

    ppmFile << "P3\n";
    ppmFile << _width << " " << _height << "\n";
    ppmFile << "255\n";

    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            sf::Color pixelColor = _image.getPixel(x, y);
            ppmFile << static_cast<int>(pixelColor.r) << " "
                    << static_cast<int>(pixelColor.g) << " "
                    << static_cast<int>(pixelColor.b) << "\n";
        }
    }
    
    ppmFile.close();
}

Image::FileSaveException::FileSaveException(const std::string& filename) {
    _message = "Failed to open file for writing: " + filename;
}

const char* Image::FileSaveException::what() const noexcept {
    return _message.c_str();
}

const char *Image::InvalidImageException::what() const noexcept {
    return "Invalid image operation"; // Placeholder message
}
const char *Image::InvalidPixelException::what() const noexcept {
    return "Invalid pixel coordinates"; // Placeholder message
}
const char *Image::InvalidColorException::what() const noexcept {
    return "Invalid color value"; // Placeholder message
}

