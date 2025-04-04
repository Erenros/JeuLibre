#pragma once
#include "System.h"
#include "StateMachineComponent.h"
#include "TimerSystem.h"
#include <SFML/Window/Event.hpp>

class StateMachineSystem : public System {
private:
    TimerSystem* timer;

public:
    StateMachineSystem() : timer(nullptr) {}
    
    void setTimer(TimerSystem* timer) {
        this->timer = timer;
    }
    
    void start() override {
        // Initialisation du système
    }
    
    void update() override {
        if (!timer) return;
        
        float deltaTime = timer->DeltaTime();
        
        // Mettre à jour toutes les machines à états
        for (auto* entity : ecsManager->getAllEntities()) {
            auto* stateMachineComponent = ecsManager->getComponent<StateMachineComponent>(entity);
            if (stateMachineComponent) {
                stateMachineComponent->update(deltaTime);
            }
        }
    }
    
    void handleEvent(const sf::Event& event) {
        // Gérer les événements pour toutes les machines à états
        for (auto* entity : ecsManager->getAllEntities()) {
            auto* stateMachineComponent = ecsManager->getComponent<StateMachineComponent>(entity);
            if (stateMachineComponent) {
                stateMachineComponent->handleEvent(event);
            }
        }
    }
};

