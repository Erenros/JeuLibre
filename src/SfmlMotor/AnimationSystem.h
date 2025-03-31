#pragma once
#include "SystemInterface.h"
#include "ECS_Manager.h"
#include "SpriteComponent.h"
#include "AnimationComponent.h"
#include <SFML/Graphics.hpp>
#include <vector>

class AnimationSystem : public ISystem {
private:
    ECS_Manager* ecsManager;

public:
    AnimationSystem(ECS_Manager* manager)
        : ecsManager(manager)
    {
    }

    virtual ~AnimationSystem() = default;

    virtual void setECSManager(ECS_Manager* manager) override {
        ecsManager = manager;
    }

    virtual void start() override {

    }

    virtual void addEntity(Entity* entity) override {

    }

    virtual void update() override {
        const std::vector<Entity*>& entities = ecsManager->getAllEntities();
        for (Entity* entity : entities) {
            SpriteComponent* spriteComp = ecsManager->getComponent<SpriteComponent>(entity);
            AnimationComponent* animComp = ecsManager->getComponent<AnimationComponent>(entity);
            if (spriteComp && animComp) {
                float deltaTime = 0.016f; // À remplacer par le vrai deltaTime de la boucle de jeu
                animComp->update(deltaTime);
                spriteComp->getSprite().setTextureRect(animComp->getCurrentFrame());
            }
        }
    }
};
