#pragma once
#include "Script.h"
#include "Transform.h"
#include "Damage.h"
#include "Rigidbody.h"
#include <iostream>

class MiniDragonScript : public Script {
private:
    Transform* transform;
    RigidBody* rigidbody;
    Damage* damage;
    bool movingRight;
    bool isDead;
    int health;
    float attackCooldown;
    float attackRange;
    int attackDamage;

public:
    MiniDragonScript();

    void start() override;
    void update() override;
    void takeDamage(int damage);
    void die();
    void attack();
};
