#include "pch.h"
#include "BasicProjectileScript.h"
#include "Transform.h"
#include "TimerSystem.h"

BasicProjectileScript::BasicProjectileScript()
    : Projectile()
{
}

void BasicProjectileScript::start() {
    Transform* transform = ecsManager->getComponent<Transform>(attachedEntity);
    if (transform) {
        setPosition(transform->getPosition());
        if (getVelocity().x == 0 && getVelocity().y == 0) {
            setVelocity({ 200.f, 0.f });
        }
        damage = 10.f;
    }
    else {
        std::cerr << "BasicProjectileScript::start - Transform component not found for the attached entity." << std::endl;
    }
}

void BasicProjectileScript::update() {
    TimerSystem* timer = ecsManager->getSystem<TimerSystem>();
    float deltaTime = timer ? timer->DeltaTime() : 0.016f;

    update(deltaTime);

    Transform* transform = ecsManager->getComponent<Transform>(attachedEntity);
    if (transform) {
        transform->setPosition(getPosition());
    }
}

void BasicProjectileScript::update(float deltaTime) {
    if (!isActive())
        return;

    move(deltaTime);
    sf::Vector2f pos = getPosition();
    if (pos.x < 0.f || pos.x > 1200.f || pos.y < 0.f || pos.y > 720.f) {
        auto* destroyComp = ecsManager->getComponent<DestroyComponent>(attachedEntity);
        if (!destroyComp) {
            destroyComp = ecsManager->addComponent<DestroyComponent>(attachedEntity);
        }
        destroyComp->markForDestruction();
        setActive(false);
    }
}




void BasicProjectileScript::onCollision(Entity* other) {
    if (!other)
        return;
    std::cout << "BasicProjectileScript collided with entity: " << other->getName() << std::endl;
    auto* destroyComp = ecsManager->getComponent<DestroyComponent>(attachedEntity);
    if (!destroyComp) {
        destroyComp = ecsManager->addComponent<DestroyComponent>(attachedEntity);
    }
    destroyComp->markForDestruction();

    setActive(false);
}
