#include "pch.h"
#include "PlayerScript.h"
#include <windows.h>

PlayerScript::PlayerScript()
    : m_RigidBody(nullptr)
    , m_InputSystem(nullptr)
    , m_Speed(100.0f)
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

void PlayerScript::updateScript(float dt) {
    if (!m_RigidBody || !m_InputSystem)
        return;

    Vector2 movement = { 0.0f, 0.0f };

    if (m_InputSystem->isKeyPressed(VK_LEFT)) {
        movement.x -= 1.0f;
    }
    if (m_InputSystem->isKeyPressed(VK_RIGHT)) {
        movement.x += 1.0f;
    }
    if (m_InputSystem->isKeyPressed(VK_UP)) {
        movement.y -= 1.0f;
    }
    if (m_InputSystem->isKeyPressed(VK_DOWN)) {
        movement.y += 1.0f;
    }

    Vector2 pos = m_RigidBody->getPosition();
    pos.x += movement.x * m_Speed * dt;
    pos.y += movement.y * m_Speed * dt;
    m_RigidBody->setPosition(pos);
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
