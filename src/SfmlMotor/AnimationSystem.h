#pragma once
#include "SystemInterface.h"
#include "ECS_Manager.h"
#include "SpriteComponent.h"
#include <SFML/Graphics.hpp>
#include <vector>

class AnimationSystem : public ISystem {
private:
    ECS_Manager* ecsManager;

public:
    AnimationSystem(ECS_Manager* manager)
        : ecsManager(manager)
    {}

    virtual ~AnimationSystem() = default;

    virtual void update() override {
        const std::vector<Entity*>& entities = ecsManager->getAllEntities();
        for (Entity* entity : entities) {
            SpriteComponent* spriteComp = ecsManager->getComponent<SpriteComponent>(entity);
            if (spriteComp && spriteComp->getAnimation()) {
                float deltaTime = 0.016f;
                spriteComp->getAnimation()->update(deltaTime);
                spriteComp->getSprite().setTextureRect(spriteComp->getAnimation()->getCurrentFrame());
            }
        }
    }
};
