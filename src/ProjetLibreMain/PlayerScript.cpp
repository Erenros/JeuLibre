#include "pch.h"
#include "PlayerScript.h"
#include <windows.h>
#include <iostream>

PlayerScript::PlayerScript()
    : m_RigidBody(nullptr)
    , m_InputSystem(nullptr)
    , m_entity(nullptr)
    , m_ecsManager(nullptr)
{
 
}

void PlayerScript::setRigidBody(RigidBody* rb) {
    m_RigidBody = rb;
}

void PlayerScript::setInputSystem(InputSystem* inputSystem) {
    m_InputSystem = inputSystem;
}

void PlayerScript::setSpeed(float speed) {
    m_Speed = speed;
}

void PlayerScript::updateScript(float dt) {
    if (!m_RigidBody || !m_InputSystem)
        return;

    Vector2 movement = { 0.0f, 0.0f };

    if (m_InputSystem->isKeyPressed('Q')) {
        movement.x -= 1.0f;
    }
    if (m_InputSystem->isKeyPressed('D')) {
        movement.x += 1.0f;
    }
    if (m_InputSystem->isKeyPressed('Z')) {
        movement.y -= 1.0f;
    }
    if (m_InputSystem->isKeyPressed('S')) {
        movement.y += 1.0f;
    }

    Vector2 pos = m_RigidBody->getPosition();
    pos.x += movement.x * m_Speed * dt;
    pos.y += movement.y * m_Speed * dt;
    m_RigidBody->setPosition(pos);

    std::cout << "New position: (" << pos.x << ", " << pos.y << ")" << std::endl;
}

void PlayerScript::update() {
    updateScript(0.016f);
}

void PlayerScript::start() {
}

void PlayerScript::setEntity(Entity* entity) {
    m_entity = entity;
}

void PlayerScript::setECSManager(ECS_Manager* manager) {
    m_ecsManager = manager;
}

Entity* PlayerScript::getEntity() const {
    return m_entity;
}
