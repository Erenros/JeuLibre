#include "pch.h"
#include "StateMachineSystem.h"

StateMachineSystem::StateMachineSystem()
    : timer(nullptr)
{
}

void StateMachineSystem::setTimer(TimerSystem* timer) {
    this->timer = timer;
}

void StateMachineSystem::start() {
    // Initialisation du système
}

void StateMachineSystem::update() {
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

void StateMachineSystem::handleEvent(const sf::Event& event) {
    // Gérer les événements pour toutes les machines à états
    for (auto* entity : ecsManager->getAllEntities()) {
        auto* stateMachineComponent = ecsManager->getComponent<StateMachineComponent>(entity);
        if (stateMachineComponent) {
            stateMachineComponent->handleEvent(event);
        }
    }
}
