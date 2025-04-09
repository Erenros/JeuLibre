#include "pch.h"
#include "CameraSystem.h"

CameraSystem::CameraSystem(ECS_Manager* manager, sf::RenderWindow* win)
    : ecsManager(manager), window(win)
{
}

CameraSystem::~CameraSystem() = default;

void CameraSystem::update() {
    const std::vector<Entity*>& entities = ecsManager->getAllEntities();

    for (Entity* entity : entities) {
        CameraComponent* camComp = ecsManager->getComponent<CameraComponent>(entity);
        if (camComp && camComp->getTarget()) {
            sf::Vector2f targetPos = camComp->getTarget()->position;
            camComp->getView().setCenter(targetPos + camComp->getOffset());
            window->setView(camComp->getView());
        }
    }
}

