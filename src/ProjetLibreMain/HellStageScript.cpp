#include "pch.h"
#include "HellStageScript.h"
#include "ColliderComponent.h"

HellStageScript::HellStageScript() : ecsManager(nullptr), eventSystem(nullptr) {}

void HellStageScript::setEntity(Entity* entity) {
}

void HellStageScript::setECSManager(ECS_Manager* manager) {
    ecsManager = manager;
    eventSystem = ecsManager->getEventSystem();
}

Entity* HellStageScript::getEntity() const {
    return nullptr;
}

void HellStageScript::start() {
}

void HellStageScript::update() {
    checkCollisions();
}

void HellStageScript::checkCollisions() {
    const auto& entities = ecsManager->getAllEntities();
    for (Entity* entity : entities) {
        ColliderComponent* collider = ecsManager->getComponent<ColliderComponent>(entity);

        if (collider) {
            for (Entity* other : entities) {
                if (entity == other) continue;

                ColliderComponent* otherCollider = ecsManager->getComponent<ColliderComponent>(other);
                if (otherCollider && collider->isCollidingWith(*otherCollider)) {
                    CollisionEvent* collisionEvent = new CollisionEvent(entity, other);
                    eventSystem->emit("CollisionEvent", collisionEvent);

                    RigidBody* rigidBody = ecsManager->getComponent<RigidBody>(entity);
                    if (rigidBody) {
                        rigidBody->setVelocity({ 0.f, 0.f });
                    }

                    rigidBody = ecsManager->getComponent<RigidBody>(other);
                    if (rigidBody) {
                        rigidBody->setVelocity({ 0.f, 0.f });
                    }
                }
            }
        }
    }
}
