#include "pch.h"
#include "PlayerScript.h"
#include <cstdlib>
#include <ctime>
#include <SFML/Window/Keyboard.hpp> // Include SFML for keyboard input
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

PlayerScript::PlayerScript() : transform(nullptr), movingRight(true), verticalSpeed(0.0f), onGround(true), isDead(false),
isRunning(false), health(100), attackCooldown(0.0f), attackRange(2.0f), attackDamage(10), jumpRequested(false) {}

void PlayerScript::start()
{
    transform = ecsManager->getComponent<Transform>(attachedEntity); // Retrieve the Transform component
    srand(static_cast<unsigned int>(time(0))); // Initialize rand() with the current time
}

void PlayerScript::update()
{
    if (isDead) {
        // The player is dead, do nothing
        std::cout << "The player is dead!" << std::endl;
        return;
    }

    float moveSpeed = isRunning ? 1.0f : 0.5f;  // Horizontal movement speed (slow if not running, fast if running)
    float jumpForce = 5.0f;  // Jump force
    float gravity = -0.2f;   // Gravity
    float groundHeight = 0.0f;  // Vertical position of the ground

    // Check if running
    isRunning = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        // La touche "A" est enfoncée
    }

    // Horizontal movement (left/right)
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
        transform->setPosition(transform->getPosition().x + moveSpeed, transform->getPosition().y);
        movingRight = true;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
        transform->setPosition(transform->getPosition().x - moveSpeed, transform->getPosition().y);
        movingRight = false;
    }

    // Jump if space is pressed
    if (onGround && sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        jumpRequested = true;  // Request a jump if space is pressed
    }

    // Jump if requested
    if (jumpRequested) {
        verticalSpeed = jumpForce;
        onGround = false;
        jumpRequested = false;
    }

    // Apply gravity
    if (!onGround) {
        verticalSpeed += gravity;
    }

    // Reposition the player on the ground if falling below
    if (transform->getPosition().y + verticalSpeed <= groundHeight) {
        transform->setPosition(transform->getPosition().x, groundHeight);
        verticalSpeed = 0.0f;
        onGround = true;
    }
    else {
        transform->setPosition(transform->getPosition().x, transform->getPosition().y + verticalSpeed);
    }

    // Handle attack
    attackCooldown -= 1.0f; // Reduce attack cooldown each frame

    if (attackCooldown <= 0.0f && sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        attack();  // Attack if 'A' key is pressed
    }

    // Display position for debugging
    std::cout << "Player position: ("
        << transform->getPosition().x << ", " << transform->getPosition().y << ")" << std::endl;
}

void PlayerScript::attack()
{
    std::cout << "The player attacks!" << std::endl;
    // The player attacks if the enemy is within a given range
    // Example: check the distance to the enemy (requires enemy position, here as an example)

    float distanceToEnemy = abs(transform->getPosition().x - enemyPosition.x); // Example enemy at a certain position

    if (distanceToEnemy <= attackRange) {
        // The enemy is within range, deal damage
        std::cout << "The enemy is within range! Damage dealt: " << attackDamage << std::endl;
        // Deal damage to the enemy (you can use another component to manage enemies)
        // enemy->takeDamage(attackDamage);
    } else {
        std::cout << "The enemy is too far to attack." << std::endl;
    }

    attackCooldown = 2.0f;  // Cooldown before being able to attack again
}

void PlayerScript::takeDamage(int damage)
{
    if (isDead) return;

    health -= damage;  // Reduce player's health

    std::cout << "The player takes damage: " << damage << " | Remaining health: " << health << std::endl;

    if (health <= 0) {
        die();  // If health is zero or less, the player dies
    }
}

void PlayerScript::die()
{
    isDead = true;
    std::cout << "The player is dead!" << std::endl;
}
