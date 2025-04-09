#pragma once
#include "Script.h"
#include "StateMachineComponent.h"
#include "Transform.h"
#include "Life.h"
#include "AnimationComponent.h"
#include "TimerSystem.h"
#include <SFML/Window/Event.hpp>

class BlueSlimeScript : public Script {
private:
    StateMachineComponent* stateMachine;
    Transform* transform;
    AnimationComponent* animationComponent;
    Life* stats;
    bool isDead;
    float detectionRange;
    float attackCooldown;
    const float attackCooldownDuration = 2.0f;

public:
    BlueSlimeScript();
    void start() override;
    void update() override;
    void handleEvent(const sf::Event& event);
    void takeDamage(int damage);
    void die();
    
    // Getters pour les statistiques
    int getCurrentHealth() const;
    int getMaxHealth() const;
    bool isAlive() const;
}; 