#pragma once

#include <libconfig.h++>
#include <array>
#include <string>
#include <algorithm>
#include <cstring> 
#include <stdexcept>
#include <dlfcn.h>
#include <vector>
#include <memory>
#include <iostream>
#include <filesystem>

inline std::string safe_setting_name(const char* name) {
    return (name ? name : "(anonymous setting)");
}

class ASetting {
    public:
        ASetting() = default;
        ~ASetting() = default;

        // Template functions
        template<typename T>
        T lookup(const libconfig::Setting &parent, const std::string &key) const {
            T value;

            if (!parent.lookupValue(key, value))
                throw InvalidTypeException(key, typeid(T).name());
            return value;
        };
        template<std::size_t N>
        void checkMustHave(const libconfig::Setting &parent, const std::array<const char *, N> &properties) {
            std::string parentName = safe_setting_name(parent.getName());
            for (const auto &property : properties) {
                if (!parent.exists(property))
                    throw MissingPropertyException(parentName, (property ? property : "(null property)"));
            }
        }
        template<std::size_t N>
        void checkAllowed(const libconfig::Setting &parent, const std::array<const char *, N> &properties) {
            std::string parentName = safe_setting_name(parent.getName());
            for (const auto &parent_property : parent) {
                const char* currentPropertyNamePtr = parent_property.getName();
                bool found = false;
                if (currentPropertyNamePtr) {
                    for (const auto& allowedProp : properties) {
                        if (allowedProp && strcmp(currentPropertyNamePtr, allowedProp) == 0) {
                            found = true;
                            break;
                        }
                    }
                }

                if (!found) {
                    std::string currentPropertyName = safe_setting_name(currentPropertyNamePtr);
                    throw InvalidPropertyException(parentName, currentPropertyName);
                }
            }
        }
        template<class Interface>
        void loadBuiltInLibrary(const char *libName, const libconfig::Setting &settings, std::vector<std::unique_ptr<Interface>> &data) {
            std::string libPath = std::string("lib/") + libName + ".so";
            std::cout << "Loading library: " << libPath << std::endl;
            
            if (!std::filesystem::exists(libPath)) {
                throw std::runtime_error("Library file not found: " + libPath);
            }

            void *handle = dlopen(libPath.c_str(), RTLD_NOW | RTLD_LOCAL);
            if (!handle) {
                std::string error = dlerror();
                throw std::runtime_error("Failed to load library " + libPath + ": " + error);
            }

            std::cout << "Successfully loaded library: " << libPath << std::endl;

            for (auto &setting : settings) {
                Interface *(*create)(const libconfig::Setting &) = (Interface *(*)(const libconfig::Setting &))dlsym(handle, "create");
                if (!create) {
                    std::string error = dlerror();
                    throw std::runtime_error("Failed to find 'create' symbol in " + libPath + ": " + error);
                }
                data.push_back(std::unique_ptr<Interface>(create(setting)));
            }
        }

    private:
        // Exception classes
        class MissingPropertyException : public std::exception {
            public:
                MissingPropertyException(const std::string &parent, const std::string &property);
                const char* what() const noexcept override;

            private:
                std::string _parent;
                std::string _property;
                std::string _message;
        };

        class InvalidPropertyException : public std::exception {
            public:
                InvalidPropertyException(const std::string &parent, const std::string &property);
                const char* what() const noexcept override;

            private:
                std::string _parent;
                std::string _property;
                std::string _message;
        };

        class InvalidTypeException : public std::exception {
            public:
                InvalidTypeException(const std::string &key, const std::string &type);
                const char* what() const noexcept override;

            private:
                std::string _key;
                std::string _type;
                std::string _message;
        };
};