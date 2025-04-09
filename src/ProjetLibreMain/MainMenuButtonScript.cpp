#include "pch.h"
#include "MiniDragonScript.h"
#include <cstdlib>
#include <ctime>

MiniDragonScript::MiniDragonScript() 
    : transform(nullptr), rigidbody(nullptr), damage(nullptr), movingRight(true), isDead(false), health(150), attackCooldown(0.0f), attackRange(2.5f), attackDamage(15) {}

void MiniDragonScript::start()
{
    transform = ecsManager->getComponent<Transform>(attachedEntity); // Retrieve the Transform component
    rigidbody = ecsManager->addComponent<RigidBody>(attachedEntity); // Add the RigidBody component
    damage = ecsManager->addComponent<Damage>(attachedEntity); // Add the Damage component
    srand(static_cast<unsigned int>(time(0))); // Initialize rand() with the current time
}

void MiniDragonScript::update()
{
    if (isDead) {
        // The mini-dragon is dead, do nothing
        std::cout << "The mini-dragon is dead!" << std::endl;
        return;
    }

    float moveSpeed = 0.6f;  // Horizontal movement speed
    float attackProbability = 0.15f;  // Probability of attack (e.g., 15%)

    // Horizontal movement (left/right)
    Vector2 position = rigidbody->getPosition();
    if (movingRight) {
        position.x += moveSpeed;
    }
    else {
        position.x -= moveSpeed;
    }
    rigidbody->setPosition(position);

    // Change direction if necessary
    if (position.x > 50.0f) {
        movingRight = false;
    }
    else if (position.x < -50.0f) {
        movingRight = true;
    }

    // Handle attack
    attackCooldown -= 1.0f; // Reduce attack cooldown each frame

    if (attackCooldown <= 0.0f) {
        // Random attack with a probability
        float attackChance = static_cast<float>(rand()) / RAND_MAX;  // Number between 0 and 1
        if (attackChance <= attackProbability) {
            attack();  // Attack if the probability is met
        }
    }

    // Update the transform position to match the rigidbody position
    transform->setPosition(position.x, position.y);

    // Debugging: display the position
    std::cout << "Mini-dragon position: ("
        << transform->getPosition().x << ", " << transform->getPosition().y << ")" << std::endl;
}

void MiniDragonScript::attack()
{
    std::cout << "The mini-dragon attacks!" << std::endl;
    // The mini-dragon attacks if the enemy is within a given range
    // Example: check the distance to the enemy (requires enemy position, here as an example)

    float distanceToEnemy = abs(transform->getPosition().x - playerPosition.x); // Example enemy at a certain position

    if (distanceToEnemy <= attackRange) {
        // The enemy is within range, deal damage
        std::cout << "The enemy is within range! Damage dealt: " << attackDamage << std::endl;
        // Deal damage to the enemy (you can use another component to manage enemies)
        // enemy->takeDamage(attackDamage);
        attackCooldown = 2.0f;  // Cooldown before being able to attack again
    }
    else {
        std::cout << "The enemy is too far to attack." << std::endl;
    }
}

void MiniDragonScript::takeDamage(int damageAmount)
{
    if (isDead) return;

    int currentDamage = damage->GetValue();
    damage->SetValue(currentDamage + damageAmount);

    health -= damageAmount;  // Reduce mini-dragon's health

    std::cout << "The mini-dragon takes damage: " << damageAmount << " | Remaining health: " << health << std::endl;

    if (health <= 0) {
        die();  // If health is zero or less, the mini-dragon dies
    }
}

void MiniDragonScript::die()
{
    isDead = true;
    std::cout << "The mini-dragon is dead!" << std::endl;
}
