#include "pch.h"
#include "RenderSystem.h"

void RenderSystem::createWindow(int width, int height, const std::string& title) {
    sf::RenderWindow window(sf::VideoMode(width, height), title); // CrÃ©er la fenÃªtre

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close(); // Fermer la fenÃªtre
        }

        window.clear(); // Effacer la fenÃªtre
        // ... dessiner ici ...
        window.display(); // Afficher le contenu
    }
}

