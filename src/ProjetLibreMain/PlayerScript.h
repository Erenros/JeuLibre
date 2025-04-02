#pragma once
#include "Script.h"
#include "Transform.h"
#include <iostream>
#include <SFML/Window/Keyboard.hpp> // Include SFML for keyboard input
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

class PlayerScript : public Script {
private:
    Transform* transform;
    bool movingRight;
    float verticalSpeed;
    bool onGround;
    bool jumpRequested;
    bool isDead;
    bool isRunning;
    int health;
    float attackCooldown;
    float attackRange;
    int attackDamage;

public:
    PlayerScript();

    void start() override;
    void update() override;
    void attack();
    void takeDamage(int damage);
    void die();
};
