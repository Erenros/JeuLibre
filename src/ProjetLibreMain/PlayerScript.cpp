#include "pch.h"
#include "PlayerScript.h"
#include <cstdlib>
#include <ctime>
#include <SFML/Window/Keyboard.hpp> // Include SFML for keyboard input
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "Life.h"
#include "../SfmlMotor/TimerSystem.h"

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
			stateMachine->update(timerSystem->DeltaTime());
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
	if (stateMachine) {
		stateMachine->changeState("Attack");
	}
}

void PlayerScript::takeDamage(int damage)
{
	if (stats) {
		stats->takeDamage(damage);
	}
}

void PlayerScript::die()
{
	isDead = true;
	std::cout << "The player is dead!" << std::endl;
}
