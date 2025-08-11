# 🌈 Raytracer Project

## Présentation
Ce projet est un raytracer modulaire en C++ utilisant des plugins dynamiques pour les primitives et les lumières. Il lit une scène depuis un fichier de configuration (au format libconfig), effectue le rendu avec gestion des ombres et sauvegarde l’image au format PPM.

## Structure du projet
- `src/` : Code source principal (Raymarcher, Raytracer, gestion de la scène…)
- `core/primitives/` : Plugins de primitives (sphere, plane, triangle…)
- `core/lights/` : Plugins de lumières (point, directional, ambient…)
- `common/` : Classes utilitaires partagées (Vec3, Ray, ASetting…)
- `includes/` : Headers principaux
- `scenes/` : Exemples de fichiers de configuration de scènes

## Fonctionnalités

- 🔌 **Support dynamique des plugins** (primitives et lumières)
- 🟠 **Primitives** : sphère, plan, triangle (extensible)
- 💡 **Lumières** : ponctuelle, directionnelle, ambiante (extensible)
- 🌑 **Gestion des ombres portées**
- 🖼️ **Rendu d’image** au format PPM
- ⚙️ **Configuration flexible** via fichiers `.cfg` (libconfig)
- 🛠️ **Build avec Makefile et CMake**

## Prérequis

- C++20 ou plus récent
- Linux OS
- libconfig++ (pour la configuration)
- SFML (pour la gestion d’image)
- CMake et Make

## Compilation

```sh
make
```
Le binaire `raytracer` sera généré à la racine du projet.

## Utilisation

```sh
./raytracer scenes/example
```
L’image sera générée sous le nom `output.ppm`.

## Exemple de configuration de scène

```cfg
camera : {
    position = { x = 0; y = -200; z = 20; };
    rotation = { x = 0; y = 0; z = 0; };
    fieldOfView = 72.0;
    resolution = { width = 1920; height = 1080; };
};

primitives : {
    spheres = (
        { x = 60; y = 50; z = 40; r = 25; color = { r = 255; g = 64; b = 64; }; }
    );
};

lights : {
    point = (
        { ambient = 0.4; diffuse = 0.6; x = 400; y = 100; z = 500; }
    );
};
```

## Contribution

Toute contribution est la bienvenue !  
Pour toute extension (nouvelles primitives, lumières…), voir la documentation du projet.

## Licence

Projet réalisé dans le cadre pédagogique d’Epitech.