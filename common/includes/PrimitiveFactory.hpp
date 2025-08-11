/*
** EPITECH PROJECT, 2025
** Raytracer [WSL: Debian]
** File description:
** PrimitiveFactory
*/

#pragma once

#include <libconfig.h++>
#include "IPrimitive.hpp"

class PrimitiveFactory {
    public:
        PrimitiveFactory() = default;
        ~PrimitiveFactory() = default;

        template<class T>
        std::unique_ptr<IPrimitive> createPrimitive(const libconfig::Setting &setting) {
            return std::make_unique<T>(setting);
        }
};