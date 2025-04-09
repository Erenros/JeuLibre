#include "pch.h"
#include "BlueSlimeScript.h"
#include "BlueSlimeStates.h"
#include "PlayerScript.h"
#include <SFML/Window/Keyboard.hpp>

BlueSlimeScript::BlueSlimeScript()
    : stateMachine(nullptr), transform(nullptr), animationComponent(nullptr),
      stats(nullptr), isDead(false), detectionRange(200.0f), attackCooldown(0.0f) {
}

void BlueSlimeScript::start() {
    // Récupérer les composants nécessaires
    transform = ecsManager->getComponent<Transform>(attachedEntity);
    animationComponent = ecsManager->getComponent<AnimationComponent>(attachedEntity);
    stats = ecsManager->getComponent<Life>(attachedEntity);

    // Créer et configurer la machine à états
    stateMachine = ecsManager->addComponent<StateMachineComponent>(attachedEntity);
    stateMachine->initialize(attachedEntity, ecsManager, "Idle");

    // Ajouter tous les états possibles
    stateMachine->addState<BlueSlimeIdleState>("Idle");
    stateMachine->addState<BlueSlimeMoveState>("Move");
    stateMachine->addState<BlueSlimeAttackState>("Attack");

    // Démarrer la machine à états
    stateMachine->start();
}

void BlueSlimeScript::update() {
    if (isDead) return;

    if (stateMachine) {
        auto timerSystem = ecsManager->getSystem<TimerSystem>();
        if (timerSystem) {
            float deltaTime = timerSystem->DeltaTime();
            stateMachine->update(deltaTime);

            // Gérer le cooldown d'attaque
            if (attackCooldown > 0.0f) {
                attackCooldown -= deltaTime;
            }

            // Vérifier si le joueur est à portée
            Entity* player = nullptr;
            // Rechercher le joueur dans l'ECS
            const std::vector<Entity*>& entities = ecsManager->getAllEntities();
            for (Entity* entity : entities) {
                if (entity && entity->getName() == "Player") {
                    player = entity;
                    break;
                }
            }
            
            if (player) {
                auto playerTransform = ecsManager->getComponent<Transform>(player);
                if (playerTransform && transform) {
                    float distance = std::abs(transform->position.x - playerTransform->position.x);
                    if (distance <= detectionRange && attackCooldown <= 0.0f) {
                        stateMachine->changeState("Attack");
                        attackCooldown = attackCooldownDuration;
                    }
                }
            }
        }
    }
}

void BlueSlimeScript::handleEvent(const sf::Event& event) {
    if (stateMachine) {
        stateMachine->handleEvent(event);
    }
}

void BlueSlimeScript::takeDamage(int damage) {
    if (stats && !isDead) {
        stats->takeDamage(damage);
        if (stats->GetValue() <= 0) {
            die();
        }
    }
}

void BlueSlimeScript::die() {
    isDead = true;
    if (animationComponent) {
        // Utiliser la méthode appropriée pour changer l'animation
        // Par exemple, si l'animation est gérée par un index
        animationComponent->setCurrentAnimationIndex(0); // Animation de mort
    }
    // Désactiver les collisions et autres composants si nécessaire
}

int BlueSlimeScript::getCurrentHealth() const {
    return stats ? stats->GetValue() : 0;
}

int BlueSlimeScript::getMaxHealth() const {
    return stats ? stats->getMaxHealth() : 0;
}

bool BlueSlimeScript::isAlive() const {
    return !isDead;
} 