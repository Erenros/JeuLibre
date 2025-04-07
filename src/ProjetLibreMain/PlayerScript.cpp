#include "pch.h"
#include "PlayerScript.h"
#include <cstdlib>
#include <ctime>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "Life.h"
#include "../SfmlMotor/TimerSystem.h"
#include "AnimationData.h"

PlayerScript::PlayerScript() : transform(nullptr), movingRight(true), verticalSpeed(0.0f), onGround(true), isDead(false),
isRunning(false), attackCooldown(0.0f), attackRange(2.0f), attackDamage(10), jumpRequested(false) {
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
			
			// Vérifier les touches de déplacement pour le debug
			static float debugTimer = 0.0f;
			debugTimer += deltaTime;
			
			if (static_cast<int>(debugTimer * 10) % 50 == 0) {
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q)) {
					std::cout << "DEBUG: Touche Q enfoncée" << std::endl;
				}
				
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
					std::cout << "DEBUG: Touche D enfoncée" << std::endl;
				}
				
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
					std::cout << "DEBUG: Touche Espace enfoncée" << std::endl;
				}
				
				if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E)) {
					std::cout << "DEBUG: Touche E enfoncée" << std::endl;
				}
				
				if (transform) {
					std::cout << "DEBUG: Position du joueur: (" << transform->getPosition().x 
							  << ", " << transform->getPosition().y << ")" << std::endl;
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
