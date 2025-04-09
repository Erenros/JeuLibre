#include "pch.h"
#include "PlayerScript.h"
#include <cstdlib>
#include <ctime>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "Life.h"
#include "TimerSystem.h"
#include "AnimationData.h"

PlayerScript::PlayerScript() : transform(nullptr), movingRight(true), verticalSpeed(0.0f), onGround(false), isDead(false),
isRunning(false), attackCooldown(0.0f), attackRange(2.0f), attackDamage(10), jumpRequested(false), experienceGained(0) {
}

void PlayerScript::start()
{
	// Récupérer les composants nécessaires
	transform = ecsManager->getComponent<Transform>(attachedEntity);
	animationComponent = ecsManager->getComponent<AnimationComponent>(attachedEntity);
	stats = ecsManager->getComponent<Life>(attachedEntity);

	// Créer et configurer la machine à états
	stateMachine = ecsManager->addComponent<StateMachineComponent>(attachedEntity);
	stateMachine->initialize(attachedEntity, ecsManager, "Idle");

	// Ajouter tous les états possibles
	stateMachine->addState<PlayerIdleState>("Idle");
	stateMachine->addState<PlayerWalkState>("Walk");
	stateMachine->addState<PlayerJumpState>("Jump");
	stateMachine->addState<PlayerAttackState>("Attack");

	// Démarrer la machine à états
	stateMachine->start();
}

void PlayerScript::applyGravity(float deltaTime) {
	if (!onGround) {
		verticalSpeed += gravity * deltaTime;
		if (verticalSpeed > maxFallSpeed) {
			verticalSpeed = maxFallSpeed;
		}
		transform->position.y += verticalSpeed * deltaTime;
	}
}

void PlayerScript::checkGroundCollision() {
	if (transform->position.y >= groundLevel) {
		transform->position.y = groundLevel;
		verticalSpeed = 0;
		onGround = true;
	}
}

void PlayerScript::update()
{
	if (stateMachine) {
		auto timerSystem = ecsManager->getSystem<TimerSystem>();
		if (timerSystem) {
			float deltaTime = timerSystem->DeltaTime();
			stateMachine->update(deltaTime);
			
			// Gérer le cooldown d'attaque
			if (attackCooldown > 0.0f) {
				attackCooldown -= deltaTime;
			}

			// Gestion du saut
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && onGround) {
				verticalSpeed = -jumpForce;
				onGround = false;
			}

			applyGravity(deltaTime);
			checkGroundCollision();
			
			// Vérifier les touches de déplacement pour le debug
			static float debugTimer = 0.0f;
			debugTimer += deltaTime;
			
			if (static_cast<int>(debugTimer * 10) % 50 == 0) {
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) {
					std::cout << "DEBUG: Touche Q enfoncee" << std::endl;
				}
				
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
					std::cout << "DEBUG: Touche D enfoncee" << std::endl;
				}
				
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E)) {
					std::cout << "DEBUG: Touche E enfoncee" << std::endl;
				}
			}
		}
	}
}

void PlayerScript::handleEvent(const sf::Event& event)
{
	if (stateMachine) {
		stateMachine->handleEvent(event);
	}
}

void PlayerScript::attack()
{
	if (stateMachine && attackCooldown <= 0.0f) {
		stateMachine->changeState("Attack");
		attackCooldown = 0.5f; // Cooldown de 0.5 secondes
	}
}

void PlayerScript::takeDamage(int damage)
{
	if (stats) {
		stats->takeDamage(damage);
		if (stats->GetValue() <= 0) {
			die();
		}
	}
}

void PlayerScript::die()
{
	isDead = true;
	std::cout << "The player is dead!" << std::endl;
	// Ajouter la logique de mort du joueur
}

// Implémentation des méthodes du système de niveau
void PlayerScript::gainExperience(int exp)
{
    if (stats) {
        stats->addExperience(exp);
        experienceGained += exp;
        
        // Afficher un message de gain d'expérience
        std::cout << "Expérience gagnée: " << exp << " (Total: " << experienceGained << ")" << std::endl;
    }
}

int PlayerScript::getLevel() const
{
    return stats ? stats->getLevel() : 1;
}

int PlayerScript::getExperience() const
{
    return stats ? stats->getExperience() : 0;
}

int PlayerScript::getExperienceToNextLevel() const
{
    return stats ? stats->getExperienceToNextLevel() : 100;
}

int PlayerScript::getMaxHealth() const
{
    return stats ? stats->getMaxHealth() : 100;
}

int PlayerScript::getCurrentHealth() const
{
    return stats ? stats->getCurrentHealth() : 100;
}

int PlayerScript::getAttack() const
{
    return stats ? stats->getAttack() : 10;
}

int PlayerScript::getDefense() const
{
    return stats ? stats->getDefense() : 5;
}

void PlayerScript::heal(int amount)
{
    if (stats) {
        stats->heal(amount);
        std::cout << "Soin reçu: " << amount << " (Santé actuelle: " << stats->getCurrentHealth() << "/" << stats->getMaxHealth() << ")" << std::endl;
    }
}
