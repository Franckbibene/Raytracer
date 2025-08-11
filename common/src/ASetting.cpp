#include "ASetting.hpp"


// Exception classes
ASetting::MissingPropertyException::MissingPropertyException(const std::string &parent, const std::string &property)
    : _parent(parent), _property(property) {}

const char *ASetting::MissingPropertyException::what() const noexcept {
    return ("Missing property: `" + _property + "` in parent: `" + _parent + "`").c_str();
}

ASetting::InvalidPropertyException::InvalidPropertyException(const std::string &parent, const std::string &property)
    : _parent(parent), _property(property) {}

const char *ASetting::InvalidPropertyException::what() const noexcept {
    return ("Invalid property: `" + _property + "` in parent: `" + _parent + "`").c_str();
}

ASetting::InvalidTypeException::InvalidTypeException(const std::string &key, const std::string &type)
    : _key(key), _type(type) {}

const char *ASetting::InvalidTypeException::what() const noexcept {
    return ("Invalid type for key: `" + _key + "`, expected type: `" + _type + "`").c_str();
}
