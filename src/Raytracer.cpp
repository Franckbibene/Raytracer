#include "Raytracer.hpp"
#include "Raymarcher.hpp"
#include "SDF.hpp"
#include <iostream>

Raytracer::Raytracer(const int ac, const char **av) {
    try {
        checkArgs(ac, av);

        libconfig::Config cfg;
        cfg.readFile(av[1]);

        const libconfig::Setting &root = cfg.getRoot();

        checkMustHave(root, mustHaveProperties);
        checkAllowed(root, allowedProperties);

        std::cout << "Loading camera..." << std::endl;
        _camera = std::make_unique<Camera>(root["camera"]);
        
        std::cout << "Loading lights..." << std::endl;
        _lights = std::make_unique<Lights>(root["lights"]);
        
        std::cout << "Loading primitives..." << std::endl;
        _primitives = std::make_unique<Primitives>(root["primitives"]);

        std::cout << "Creating image..." << std::endl;
        Image image(root["image"]);

        std::cout << "Building SDF..." << std::endl;
        SDF sceneSDF;

        for (const auto &primitive : _primitives->getPrimitives()) {
            sceneSDF.add([&primitive](float x, float y, float z) {
                try {
                    Vec3 point(x, y, z);
                    return primitive->getDistance(point);
                } catch (const std::exception &e) {
                    std::cerr << "Error in primitive distance calculation: " << e.what() << std::endl;
                    throw;
                }
            });
        }

        std::cout << "Setting up raymarcher..." << std::endl;
        Raymarcher raymarcher;
        raymarcher.setCamera(_camera.get());
        raymarcher.setLights(_lights.get());
        raymarcher.setPrimitives(_primitives.get());
        raymarcher.setImage(&image);

        std::cout << "Drawing image..." << std::endl;
        raymarcher.drawImage(sceneSDF);
        
        std::cout << "Saving image..." << std::endl;
        raymarcher.saveImage();
    }
    catch (const InvalidArgument &e) {
        std::cerr << "Usage: ./raytracer <SCENE_FILE>\n  SCNE_FILE: scene configuration\n";
        std::exit(84);
    } catch (const libconfig::FileIOException &e) {
        std::cerr << "File I/O error while reading config.\n";
        std::exit(84);
    } catch (const libconfig::ParseException &e) {
        std::cerr << "Parse error at " << e.getFile() << ":"
            << e.getLine() << " - " << e.getError() << '\n';
        std::exit(84);
    } catch (const libconfig::SettingNotFoundException &e) {
        std::cerr << "Missing setting: " << e.getPath() << '\n';
        std::exit(84);
    } catch (const std::exception &e) {
        std::cerr << "[ERROR] " << e.what() << std::endl;
        std::exit(84);
    }
}

Raytracer::~Raytracer() {
}

void Raytracer::checkArgs(const int ac, const char **av) {
    if (ac != 2 || !av[1]) {
        throw InvalidArgument();
    }
}

const char *Raytracer::InvalidArgument::what() const noexcept {
    return "Invalid argument";
}

const char *Raytracer::MissingFileException::what() const noexcept {
    return "Missing file";
}

const char *Raytracer::InvalidFileException::what() const noexcept {
    return "Invalid file";
}

const char *Raytracer::InvalidSceneException::what() const noexcept {
    return "Invalid scene";
}