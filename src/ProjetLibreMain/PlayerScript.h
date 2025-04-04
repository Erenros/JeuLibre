#pragma once
#include "Script.h"
#include "StateMachineComponent.h"
#include "PlayerStates.h"
#include "Transform.h"
#include "Life.h"
#include "AnimationComponent.h"
#include <SFML/Window/Event.hpp>
#include <string>

class PlayerScript : public Script {
private:
    StateMachineComponent* stateMachine;
    Transform* transform;
    AnimationComponent* animationComponent;
    Life* stats;
    bool movingRight;
    float verticalSpeed;
    bool onGround;
    bool jumpRequested;
    bool isDead;
    bool isRunning;
    float attackCooldown;
    float attackRange;
    int attackDamage;

public:
    PlayerScript();
    void start() override;
    void update() override;
    void handleEvent(const sf::Event& event);
    void attack();
    void takeDamage(int damage);
    void die();
};
