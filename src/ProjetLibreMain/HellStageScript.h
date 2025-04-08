#pragma once
#include "Rigidbody.h"
#include "ECS_Manager.h"
#include "ColliderComponent.h"
#include "EventSystem.h"
#include "CollisionEvent.h"
#include "HellStageScript.h"
#include <iostream>

class HellStageScript : public IScript {
private:
    ECS_Manager* ecsManager;
    EventSystem* eventSystem;

public:
    HellStageScript();
    virtual ~HellStageScript() = default;

    void setEntity(Entity* entity) override;
    void setECSManager(ECS_Manager* manager) override;
    Entity* getEntity() const override;

    void start() override;
    void update() override;

private:
    void checkCollisions();
};
