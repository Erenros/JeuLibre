#pragma once
#include "SystemInterface.h"
#include "ECS_Manager.h"
#include "SpriteComponent.h"
#include "AnimationComponent.h"
#include "TimerSystem.h"
#include <SFML/Graphics.hpp>
#include <vector>

class AnimationSystem : public ISystem {
private:
    ECS_Manager* ecsManager;
    TimerSystem* timerSystem;
    int frameCounter;

public:
    AnimationSystem()
        : ecsManager(nullptr), timerSystem(nullptr), frameCounter(0)
    {
    }

    virtual ~AnimationSystem() = default;

    virtual void setECSManager(ECS_Manager* manager) override {
        ecsManager = manager;
        timerSystem = ecsManager->getSystem<TimerSystem>();
        std::cout << "AnimationSystem: ECS Manager set, TimerSystem " 
                  << (timerSystem ? "found" : "not found") << std::endl;
    }

    virtual void start() override {
        // S'assurer que le TimerSystem est disponible
        if (!timerSystem) {
            timerSystem = ecsManager->getSystem<TimerSystem>();
            std::cout << "AnimationSystem: Start - TimerSystem " 
                      << (timerSystem ? "found" : "not found") << std::endl;
        }
    }

    virtual void addEntity(Entity* entity) override {
        // Pas besoin de stocker les entités car on les récupère via l'ECS Manager
    }

    virtual void update() override {
        frameCounter++;
        
        if (!timerSystem) {
            std::cout << "AnimationSystem: TimerSystem non disponible" << std::endl;
            return;
        }

        float deltaTime = timerSystem->DeltaTime();
        
        // Log toutes les 60 frames
        //if (frameCounter % 60 == 0) {
        //    std::cout << "\n=== Animation Frame " << frameCounter << " ===" << std::endl;
        //    std::cout << "AnimationSystem: deltaTime = " << deltaTime << std::endl;
        //}

        const std::vector<Entity*>& entities = ecsManager->getAllEntities();
        for (Entity* entity : entities) {
            SpriteComponent* spriteComp = ecsManager->getComponent<SpriteComponent>(entity);
            AnimationComponent* animComp = ecsManager->getComponent<AnimationComponent>(entity);
            if (spriteComp && animComp) {
                sf::IntRect currentFrame = animComp->getCurrentFrame();
                //std::cout << "Entity " << entity->getName() 
                //          << " - Current frame: [" << currentFrame.position.x << ", " 
                //          << currentFrame.position.y << ", " << currentFrame.size.x 
                //          << ", " << currentFrame.size.y << "]" << std::endl;
                
                animComp->update(deltaTime);
                spriteComp->getSprite().setTextureRect(animComp->getCurrentFrame());
            }
        }
    }
};
