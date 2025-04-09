    #pragma once
#include "Script.h"
#include "Transform.h"
#include "Damage.h"
#include "Rigidbody.h"
#include <iostream>

class SwordSkeletonScript : public Script {
private:
    Transform* transform;
    RigidBody* rigidbody;
    Damage* damage;
    bool movingRight;
    float verticalSpeed;
    bool onGround;
    bool jumpRequested;
    bool isDead;
    bool isRunning;
    bool isProtecting;
    int health;
    float attackCooldown;
    float attackRange;
    int attackDamage;

public:
    SwordSkeletonScript();

    void start() override;
    void update() override;
    void takeDamage(int damage);
    void die();
    void attack();
    void protect();
};
