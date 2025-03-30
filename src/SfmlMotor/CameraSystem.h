#pragma once
#include "SystemInterface.h"
#include "ECS_Manager.h"
#include "CameraComponent.h"
#include "SpriteComponent.h"
#include <SFML/Graphics.hpp>

class CameraSystem : public ISystem {
private:
    ECS_Manager* ecsManager;
    sf::RenderWindow* window;

public:
    CameraSystem(ECS_Manager* manager, sf::RenderWindow* win)
        : ecsManager(manager), window(win) {}

    virtual ~CameraSystem() = default;

    void update() override {
        const std::vector<Entity*>& entities = ecsManager->getAllEntities();
        for (Entity* entity : entities) {
            CameraComponent* camComp = ecsManager->getComponent<CameraComponent>(entity);
            if (camComp && camComp->getTarget()) {
                SpriteComponent* targetSprite = ecsManager->getComponent<SpriteComponent>(camComp->getTarget());
                if (targetSprite) {
                    sf::Vector2f targetPos = targetSprite->getSprite().getPosition();
                    camComp->getView().setCenter(targetPos + camComp->getOffset());
                    window->setView(camComp->getView());
                }
            }
        }
    }
};
