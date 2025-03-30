#pragma once
<<<<<<< Updated upstream
#include "System.h"
#include "ComponentTransform.h"
#include "ComponentRenderer.h"
#include "GraphicsEngine.h"

// RenderSystem.h
class RenderSystem : public System {
private:
    GraphicsEngine* m_graphicsEngine;

public:
    RenderSystem();
    void Init(GraphicsEngine* graphics);
    void start() override;
    void update() override;
    void addEntity(Entity* entity) override;

private:
    void RenderEntity(Entity* entity);
};
=======
#include <SFML/Graphics.hpp>
#include <string>

class RenderSystem {
private:
    sf::RenderWindow window;
public:
    void createWindow(int width, int height, const std::string& title) {
        window.create(sf::VideoMode(width, height), title);
    }

    sf::RenderWindow& getWindow() {
        return window;
    }
};
>>>>>>> Stashed changes
