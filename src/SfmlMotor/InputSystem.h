#pragma once
#include "System.h"
#include <windows.h>

class InputSystem : public System {
public:
    InputSystem() = default;
    virtual ~InputSystem() = default;

    void start() override {
        // Pas besoin d'initialisation sp�ciale pour les inputs Windows
    }

    void update() override {
        // Mise � jour � chaque frame
    }

    // V�rifie si une touche est enfonc�e
    bool isKeyPressed(int key);

    // Obtient la position de la souris
    POINT getMousePosition();

    // V�rifie si un bouton de souris est enfonc�
    bool isMouseButtonPressed(int button);
};