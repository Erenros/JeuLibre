#pragma once
#include "RigidBody.h"
#include "InputSystem.h"
#include "ScriptInterface.h"
#include "Entity.h"
#include "ECS_Manager.h"
#include "Component.h"
#include <string>

class PlayerScript : public Component, public IScript {
public:
    PlayerScript();

    virtual ~PlayerScript() = default;

    void updateScript(float dt);

    void update() override;

    void start() override;

    void setEntity(Entity* entity) override;
    void setECSManager(ECS_Manager* manager) override;
    Entity* getEntity() const override;

    void setRigidBody(RigidBody* rb);
    void setInputSystem(InputSystem* inputSystem);

    void setSpeed(float speed);

    virtual std::string GetComponentName() const override { return "PlayerScript"; }

private:
    RigidBody* m_RigidBody;
    InputSystem* m_InputSystem;
    float m_Speed;

    Entity* m_entity;
    ECS_Manager* m_ecsManager;
};
