# 📚 Documentation avancée — Raytracer

## Ajouter de nouvelles primitives

Pour ajouter une nouvelle primitive (ex : tore, cube…) :

1. **Créer un dossier** dans `core/primitives/` (ex : `torus/`).
2. **Créer deux fichiers** :
    - `Torus.hpp` : hérite de `APrimitive`
    - `Torus.cpp` : implémente le constructeur, la méthode `getDistance(const Vec3&) const` (SDF), et la gestion de la couleur.
3. **Déclarer la fonction d’export** :
    ```cpp
    extern "C" IPrimitive *create(const libconfig::Setting &setting) {
        return new Torus(setting);
    }
    ```
4. **Ajouter un `CMakeLists.txt`** dans le dossier pour compiler la primitive en plugin partagé :
    ```cmake
    add_library(primitive_torus SHARED Torus.cpp)
    target_include_directories(primitive_torus PUBLIC
        ${CMAKE_SOURCE_DIR}/common/includes
        ${CMAKE_SOURCE_DIR}/common/includes/interfaces
    )
    target_link_libraries(primitive_torus PRIVATE common)
    ```
5. **Mettre à jour la configuration de la scène** pour utiliser la nouvelle primitive :
    ```cfg
    primitives : {
        torus = (
            { x = 0; y = 0; z = 0; r = 30; R = 80; color = { r = 255; g = 255; b = 0; }; }
        );
    };
    ```
6. **(Optionnel)** : Adapter la classe `Primitives` si tu ajoutes un nouveau type de primitive (ex : ajouter `"torus"` dans `allowedProperties`).

---

## Ajouter de nouvelles lumières

1. **Créer un dossier** dans `core/lights/` (ex : `spot/`).
2. **Créer deux fichiers** :
    - `Spot.hpp` : hérite de `ILight`
    - `Spot.cpp` : implémente les méthodes nécessaires (`getType()`, `getPosition()`, etc).
3. **Déclarer la fonction d’export** :
    ```cpp
    extern "C" ILight *create(const libconfig::Setting &setting) {
        return new Spot(setting);
    }
    ```
4. **Ajouter un `CMakeLists.txt`** pour compiler la lumière en plugin partagé.
5. **Mettre à jour la configuration de la scène** pour utiliser la nouvelle lumière :
    ```cfg
    lights : {
        spot = (
            { x = 0; y = 100; z = 0; directionX = 0; directionY = -1; directionZ = 0; angle = 30; intensity = 1.0; color = { r = 255; g = 255; b = 255; }; }
        );
    };
    ```
6. **(Optionnel)** : Adapter la classe `Lights` si tu ajoutes un nouveau type de lumière (ex : ajouter `"spot"` dans `allowedProperties`).

---

## Design Patterns utilisés

### 1. **Plugin (Factory Dynamique)**
- Les primitives et lumières sont chargées dynamiquement via des bibliothèques partagées (`.so`) grâce à `dlopen` et `dlsym`.
- Chaque plugin expose une fonction `create` qui instancie la classe correspondante.
- Permet d’ajouter des fonctionnalités sans recompiler le cœur du raytracer.

### 2. **Factory**
- Les classes `Primitives` et `Lights` utilisent des méthodes génériques (`loadBuiltInLibrary`) pour instancier dynamiquement les objets à partir des plugins selon la configuration.

### 3. **Interface/Abstraction**
- Toutes les primitives héritent de l’interface `IPrimitive` (via `APrimitive`).
- Toutes les lumières héritent de l’interface `ILight`.
- Permet de manipuler les objets via des pointeurs sur interface, facilitant l’extension et la modularité.

### 4. **RAII et Smart Pointers**
- Utilisation de `std::unique_ptr` pour la gestion mémoire automatique des objets dynamiquement alloués (primitives, lumières).

### 5. **Exception**
- Gestion des erreurs et des propriétés manquantes/invalides via des exceptions personnalisées dans `ASetting`.

---

## Résumé

- **Ajout d’une primitive/lumière** = nouveau dossier, héritage de l’interface, export d’une fonction `create`, compilation en plugin, et ajout dans la config.
- **Architecture** : totalement modulaire, extensible, et découplée grâce à l’utilisation de plugins dynamiques et d’interfaces.
- **Design patterns** : Plugin, Factory, Interface, RAII, Exception.

Pour toute extension, inspirez-vous des dossiers existants (`sphere`, `plane`, `point`, `directional`, etc).