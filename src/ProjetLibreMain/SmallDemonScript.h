#pragma once
#include "Script.h"
#include "Transform.h"
#include "Rigidbody.h"
#include <iostream>

class WaitressScript : public Script {
private:
    Transform* transform;
    RigidBody* rigidbody;
    bool movingRight;
    float verticalSpeed;
    bool onGround;
    bool isRunning;

public:
    WaitressScript();

    void start() override;
    void update() override;
    void move();  // Gérer le mouvement du personnage
};
