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
#include "CollisionEvent.h"
#include <chrono>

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
	
	// S'abonner aux événements de collision
	ecsManager->getEventSystem()->subscribe("Collision", [this](Event* event) {
		if (auto collisionEvent = dynamic_cast<CollisionEvent*>(event)) {
			// Vérifier si l'une des entités est le joueur
			if (collisionEvent->entityA == attachedEntity || collisionEvent->entityB == attachedEntity) {
				// Trouver l'autre entité
				Entity* otherEntity = (collisionEvent->entityA == attachedEntity) ? 
									 collisionEvent->entityB : collisionEvent->entityA;
				
				if (otherEntity->getName() == "PlayerPlatform") {
					std::cout << "Platform collision detected with: " << otherEntity->getName() << std::endl;
					this->handlePlatformCollision(otherEntity);
				}
			}
		}
	});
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

void PlayerScript::handlePlatformCollision(Entity* platform) {
	if (!platform || !transform) return;
	
	auto platformCollider = ecsManager->getComponent<ColliderComponent>(platform);
	auto playerCollider = ecsManager->getComponent<ColliderComponent>(attachedEntity);
	
	if (!platformCollider || !playerCollider) return;
	
	// Récupérer les rectangles de collision
	const sf::FloatRect& platformBounds = platformCollider->getBoundingBox();
	const sf::FloatRect& playerBounds = playerCollider->getBoundingBox();
	
	// Calculer les positions relatives
	float playerBottom = playerBounds.position.y + playerBounds.size.y;
	float playerTop = playerBounds.position.y;
	float platformTop = platformBounds.position.y;
	
	// Vérifier le chevauchement horizontal
	bool isOverlappingHorizontally = playerBounds.position.x + playerBounds.size.x > platformBounds.position.x && 
									playerBounds.position.x < platformBounds.position.x + platformBounds.size.x;
	
	// Vérifier si le joueur est au-dessus de la plateforme
	const float collisionMargin = 20.0f; // Augmentation de la marge de collision
	bool isAbovePlatform = playerBottom >= platformTop - collisionMargin && 
						  playerBottom <= platformTop + collisionMargin;
	
	// Debug des positions uniquement lors des changements significatifs
	static float lastPlayerBottom = 0;
	if (std::abs(lastPlayerBottom - playerBottom) > 1.0f) {
		std::cout << "Position joueur - Bottom: " << playerBottom 
				  << ", Platform top: " << platformTop 
				  << ", Vitesse: " << verticalSpeed 
				  << ", Chevauchement H: " << isOverlappingHorizontally 
				  << ", Au-dessus: " << isAbovePlatform << std::endl;
		lastPlayerBottom = playerBottom;
	}
	
	// Si le joueur est au-dessus de la plateforme et descend ou est stationnaire
	if (isOverlappingHorizontally && isAbovePlatform && verticalSpeed >= 0) {
		// Placer le joueur sur la plateforme
		float newY = platformTop - playerBounds.size.y;
		transform->position.y = newY;
		playerCollider->setPosition(transform->position.x, newY);
		verticalSpeed = 0;
		onGround = true;
		
		std::cout << "Collision résolue - Joueur placé à Y: " << newY << std::endl;
	}
	// Si le joueur monte et heurte le dessous de la plateforme
	else if (isOverlappingHorizontally && 
			 playerTop <= platformTop + platformBounds.size.y && 
			 playerTop >= platformTop + platformBounds.size.y - collisionMargin && 
			 verticalSpeed < 0) {
		// Arrêter le mouvement vertical
		verticalSpeed = 0;
		transform->position.y = platformTop + platformBounds.size.y;
		playerCollider->setPosition(transform->position.x, transform->position.y);
	}
}

void PlayerScript::update()
{
	if (!stateMachine || !transform) return;

	auto timerSystem = ecsManager->getSystem<TimerSystem>();
	if (!timerSystem) return;

	float deltaTime = timerSystem->DeltaTime();
	stateMachine->update(deltaTime);
	
	// Gérer le cooldown d'attaque
	if (attackCooldown > 0.0f) {
		attackCooldown -= deltaTime;
	}

	auto playerCollider = ecsManager->getComponent<ColliderComponent>(attachedEntity);
	if (!playerCollider) return;

	// Gestion du saut
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && onGround) {
		verticalSpeed = -jumpForce;
		onGround = false;
		std::cout << "Saut initié - Vitesse initiale: " << verticalSpeed << std::endl;
	}

	// Appliquer la gravité et mettre à jour la position
	if (!onGround) {
		float oldVerticalSpeed = verticalSpeed;
		verticalSpeed += gravity * deltaTime;
		if (verticalSpeed > maxFallSpeed) {
			verticalSpeed = maxFallSpeed;
		}
		
		float oldY = transform->position.y;
		transform->position.y += verticalSpeed * deltaTime;
		
		// Synchroniser la position du collider
		playerCollider->setPosition(transform->position.x, transform->position.y);
		
		// Vérifier les collisions avec toutes les plateformes
		const auto& entities = ecsManager->getAllEntities();
		for (Entity* entity : entities) {
			if (entity->getName() == "PlayerPlatform") {
				handlePlatformCollision(entity);
			}
		}

		// Debug du mouvement vertical
		if (std::abs(oldVerticalSpeed - verticalSpeed) > 50.0f || std::abs(oldY - transform->position.y) > 5.0f) {
			std::cout << "Mouvement vertical - Y: " << transform->position.y 
					  << ", Vitesse: " << verticalSpeed 
					  << ", Au sol: " << onGround << std::endl;
		}
	}

	// Vérifier si le joueur est toujours sur une plateforme
	if (onGround) {
		bool stillOnPlatform = false;
		const auto& entities = ecsManager->getAllEntities();
		for (Entity* entity : entities) {
			if (entity->getName() == "PlayerPlatform") {
				auto platformCollider = ecsManager->getComponent<ColliderComponent>(entity);
				if (platformCollider) {
					const sf::FloatRect& platformBounds = platformCollider->getBoundingBox();
					const sf::FloatRect& playerBounds = playerCollider->getBoundingBox();
					
					// Vérifier si le joueur est toujours au-dessus de la plateforme
					bool isOverlappingHorizontally = playerBounds.position.x + playerBounds.size.x > platformBounds.position.x && 
												   playerBounds.position.x < platformBounds.position.x + platformBounds.size.x;
					
					if (isOverlappingHorizontally) {
						stillOnPlatform = true;
						break;
					}
				}
			}
		}
		
		// Si le joueur n'est plus sur une plateforme, il commence à tomber
		if (!stillOnPlatform) {
			onGround = false;
			verticalSpeed = 0; // Commencer avec une vitesse nulle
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
		// Vérifier si le joueur est déjà mort
		if (stats->getCurrentHealth() > 0) {
			std::cout << "\n=== DÉGÂTS REÇUS ===" << std::endl;
			std::cout << "Montant des dégâts: " << damage << std::endl;
			std::cout << "Vie avant dégâts: " << stats->getCurrentHealth() << "/" << stats->getMaxHealth() << std::endl;

			// Utiliser le TimerSystem pour l'horodatage
			if (auto timerSystem = ecsManager->getSystem<TimerSystem>()) {
				std::cout << "Temps de jeu lors des dégâts: " << timerSystem->TotalTime() << " secondes" << std::endl;
			}

			stats->takeDamage(damage);

			std::cout << "Vie après dégâts: " << stats->getCurrentHealth() << "/" << stats->getMaxHealth() << std::endl;
		}

		// Vérifier si le joueur est mort
		if (stats->getCurrentHealth() <= 0 && !isDead) {
			isDead = true; // Marquer le joueur comme mort
			std::cout << "ÉTAT CRITIQUE: Le joueur est mort!" << std::endl;
			die();
		}
		if (stats->getCurrentHealth() > 0) 
		{
			std::cout << "===================" << std::endl;
		}
	}

}

void PlayerScript::die()
{
	isDead = true;
	std::cout << "The player is dead!" << std::endl;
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
