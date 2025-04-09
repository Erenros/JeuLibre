#include "pch.h"
#include <thread>
#include <chrono>
#include "LancerSkeletonScript.h"
#include <cstdlib>
#include <ctime>

LancerSkeletonScript::LancerSkeletonScript() 
    : transform(nullptr), rigidbody(nullptr), damage(nullptr), movingRight(true), verticalSpeed(0.0f), onGround(true), jumpRequested(false),
      isDead(false), isRunning(false), isProtecting(false), health(100), attackCooldown(0.0f), attackRange(3.0f), attackDamage(15) {}

void LancerSkeletonScript::start()
{
    transform = ecsManager->getComponent<Transform>(attachedEntity); // Retrieve the Transform component
    rigidbody = ecsManager->addComponent<RigidBody>(attachedEntity); // Add the RigidBody component
    damage = ecsManager->addComponent<Damage>(attachedEntity); // Add the Damage component
    srand(static_cast<unsigned int>(time(0))); // Initialize rand() with the current time
}

void LancerSkeletonScript::update()
{
    if (isDead) {
        // The skeleton is dead, do nothing
        std::cout << "The skeleton is dead!" << std::endl;
        return;
    }

    float moveSpeed = isRunning ? 1.0f : 0.5f;  // Horizontal movement speed (slow if not running, fast if running)
    float jumpForce = 5.0f;  // Jump force
    float gravity = -0.2f;   // Gravity
    float groundHeight = 0.0f;  // Vertical position of the ground
    float attackProbability = 0.1f;  // Probability of attack (e.g., 10%)
    float blockProbability = 0.1f;  // Probability of blocking (e.g., 10%)
    float jumpConditionX = 30.0f;  // X position threshold for the skeleton to jump (e.g., 30.0f)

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

    // Specific condition for jumping: if the X position exceeds the threshold
    if (onGround && position.x > jumpConditionX) {
        jumpRequested = true;  // Request a jump if the condition is met
    }

    // Jump if requested
    if (jumpRequested) {
        Vector2 velocity = rigidbody->getVelocity();
        velocity.y = jumpForce;
        rigidbody->setVelocity(velocity);
        onGround = false;
        jumpRequested = false;
    }

    // Apply gravity
    if (!onGround) {
        Vector2 velocity = rigidbody->getVelocity();
        velocity.y += gravity;
        rigidbody->setVelocity(velocity);
    }

    // Reposition the skeleton on the ground if falling below
    if (position.y + verticalSpeed <= groundHeight) {
        position.y = groundHeight;
        verticalSpeed = 0.0f;
        onGround = true;
    }
    else {
        position.y += verticalSpeed;
    }
    rigidbody->setPosition(position);

    // Update the transform position to match the rigidbody position
    transform->setPosition(position.x, position.y);

    // Handle attack
    attackCooldown -= 1.0f; // Reduce attack cooldown each frame

    if (attackCooldown <= 0.0f) {
        // Random attack with a probability
        float attackChance = static_cast<float>(rand()) / RAND_MAX;  // Number between 0 and 1
        if (attackChance <= attackProbability) {
            attack();  // Attack if the probability is met
        }
    }

    // Handle blocking
    float blockChance = static_cast<float>(rand()) / RAND_MAX;  // Number between 0 and 1
    if (blockChance <= blockProbability) {
        protect();  // Block if the probability is met
    }

    // Debugging: display the position
    std::cout << "Skeleton position: ("
        << transform->getPosition().x << ", " << transform->getPosition().y << ")" << std::endl;
}

void LancerSkeletonScript::attack()
{
    std::cout << "The skeleton attacks!" << std::endl;
    // The skeleton attacks if the enemy is within a given range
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

void LancerSkeletonScript::takeDamage(int damageAmount)
{
    if (isDead) return;

    if (isProtecting) {
        damageAmount /= 2;  // Reduce damage by half if the skeleton is in protection mode
    }

    int currentDamage = damage->GetValue();
    damage->SetValue(currentDamage + damageAmount);

    health -= damageAmount;  // Reduce skeleton's health

    std::cout << "The skeleton takes damage: " << damageAmount << " | Remaining health: " << health << std::endl;

    if (health <= 0) {
        die();  // If health is zero or less, the skeleton dies
    }
}

void LancerSkeletonScript::die()
{
    isDead = true;
    std::cout << "The skeleton is dead!" << std::endl;
}

void LancerSkeletonScript::protect()
{
    isProtecting = true;
    std::cout << "The skeleton protects itself!" << std::endl;

    // Block for 1 second
    std::this_thread::sleep_for(std::chrono::seconds(1));
    isProtecting = false;
}
