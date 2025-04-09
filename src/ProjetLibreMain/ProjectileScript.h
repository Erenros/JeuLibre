#pragma once
#include "Script.h"
#include "Transform.h"
#include "Damage.h"
#include "Rigidbody.h"
#include <iostream>

class SmallDemonScript : public Script {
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
    SmallDemonScript();

    void start() override;
    void update() override;
    void takeDamage(int damage);
    void die();
    void attack();
};
