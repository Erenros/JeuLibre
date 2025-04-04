#pragma once
#include "State.h"
#include "Transform.h"
#include "AnimationComponent.h"
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Event.hpp>
#include <string>

// État d'inactivité (Idle)
class PlayerIdleState : public State {
private:
    AnimationComponent* animationComponent;
    float idleTimer;

public:
    PlayerIdleState(Entity* entity, ECS_Manager* ecsManager) 
        : State(entity, ecsManager), animationComponent(nullptr), idleTimer(0.0f) {}
    
    void enter() override {
        // Configurer l'animation d'inactivité
        animationComponent = ecsManager->getComponent<AnimationComponent>(entity);
        if (animationComponent) {
            // Définir l'animation d'inactivité
            // animationComponent->setAnimation("idle");
        }
        idleTimer = 0.0f;
    }
    
    void exit() override {
        // Nettoyage si nécessaire
    }
    
    void update(float deltaTime) override {
        idleTimer += deltaTime;
        
        // Vérifier les conditions de transition
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || 
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            // Transition vers l'état de marche
        }
        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            // Transition vers l'état de saut
        }
        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            // Transition vers l'état d'attaque
        }
    }
    
    void handleEvent(const sf::Event& event) override {
        // Gérer les événements spécifiques à l'état d'inactivité
    }
    
    bool shouldTransitionTo(const std::string& stateName) override {
        if (stateName == "Walk") {
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || 
                   sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
        }
        else if (stateName == "Jump") {
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
        }
        else if (stateName == "Attack") {
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
        }
        return false;
    }
    
    std::string getName() const override {
        return "Idle";
    }
};

// État de marche (Walk)
class PlayerWalkState : public State {
private:
    AnimationComponent* animationComponent;
    Transform* transform;
    float moveSpeed;

public:
    PlayerWalkState(Entity* entity, ECS_Manager* ecsManager) 
        : State(entity, ecsManager), animationComponent(nullptr), transform(nullptr), moveSpeed(5.0f) {}
    
    void enter() override {
        // Configurer l'animation de marche
        animationComponent = ecsManager->getComponent<AnimationComponent>(entity);
        transform = ecsManager->getComponent<Transform>(entity);
        
        if (animationComponent) {
            // Définir l'animation de marche
            // animationComponent->setAnimation("walk");
        }
    }
    
    void exit() override {
        // Nettoyage si nécessaire
    }
    
    void update(float deltaTime) override {
        if (!transform) return;
        
        // Déplacer le joueur
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            transform->setPosition(transform->getPosition().x + moveSpeed * deltaTime, transform->getPosition().y);
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            transform->setPosition(transform->getPosition().x - moveSpeed * deltaTime, transform->getPosition().y);
        }
        
        // Vérifier les conditions de transition
        if (!sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && 
            !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            // Transition vers l'état d'inactivité
        }
        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            // Transition vers l'état de saut
        }
        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            // Transition vers l'état d'attaque
        }
    }
    
    void handleEvent(const sf::Event& event) override {
        // Gérer les événements spécifiques à l'état de marche
    }
    
    bool shouldTransitionTo(const std::string& stateName) override {
        if (stateName == "Idle") {
            return !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && 
                   !sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
        }
        else if (stateName == "Jump") {
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);
        }
        else if (stateName == "Attack") {
            return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
        }
        return false;
    }
    
    std::string getName() const override {
        return "Walk";
    }
};

// État de saut (Jump)
class PlayerJumpState : public State {
private:
    AnimationComponent* animationComponent;
    Transform* transform;
    float jumpForce;
    float gravity;
    float verticalVelocity;
    bool isJumping;

public:
    PlayerJumpState(Entity* entity, ECS_Manager* ecsManager) 
        : State(entity, ecsManager), animationComponent(nullptr), transform(nullptr), 
          jumpForce(10.0f), gravity(20.0f), verticalVelocity(0.0f), isJumping(false) {}
    
    void enter() override {
        // Configurer l'animation de saut
        animationComponent = ecsManager->getComponent<AnimationComponent>(entity);
        transform = ecsManager->getComponent<Transform>(entity);
        
        if (animationComponent) {
            // Définir l'animation de saut
            // animationComponent->setAnimation("jump");
        }
        
        // Initialiser le saut
        verticalVelocity = jumpForce;
        isJumping = true;
    }
    
    void exit() override {
        // Nettoyage si nécessaire
    }
    
    void update(float deltaTime) override {
        if (!transform) return;
        
        // Appliquer la gravité
        verticalVelocity -= gravity * deltaTime;
        
        // Mettre à jour la position verticale
        transform->setPosition(transform->getPosition().x, transform->getPosition().y - verticalVelocity * deltaTime);
        
        // Vérifier si le joueur est au sol
        if (transform->getPosition().y >= 0.0f) {
            transform->setPosition(transform->getPosition().x, 0.0f);
            isJumping = false;
        }
        
        // Vérifier les conditions de transition
        if (!isJumping) {
            // Transition vers l'état d'inactivité ou de marche
        }
    }
    
    void handleEvent(const sf::Event& event) override {
        // Gérer les événements spécifiques à l'état de saut
    }
    
    bool shouldTransitionTo(const std::string& stateName) override {
        if (stateName == "Idle" || stateName == "Walk") {
            return !isJumping;
        }
        return false;
    }
    
    std::string getName() const override {
        return "Jump";
    }
};

// État d'attaque (Attack)
class PlayerAttackState : public State {
private:
    AnimationComponent* animationComponent;
    float attackTimer;
    float attackDuration;
    bool isAttacking;

public:
    PlayerAttackState(Entity* entity, ECS_Manager* ecsManager) 
        : State(entity, ecsManager), animationComponent(nullptr), 
          attackTimer(0.0f), attackDuration(0.5f), isAttacking(false) {}
    
    void enter() override {
        // Configurer l'animation d'attaque
        animationComponent = ecsManager->getComponent<AnimationComponent>(entity);
        
        if (animationComponent) {
            // Définir l'animation d'attaque
            // animationComponent->setAnimation("attack");
        }
        
        // Initialiser l'attaque
        attackTimer = 0.0f;
        isAttacking = true;
    }
    
    void exit() override {
        // Nettoyage si nécessaire
    }
    
    void update(float deltaTime) override {
        attackTimer += deltaTime;
        
        // Vérifier si l'attaque est terminée
        if (attackTimer >= attackDuration) {
            isAttacking = false;
        }
        
        // Vérifier les conditions de transition
        if (!isAttacking) {
            // Transition vers l'état d'inactivité ou de marche
        }
    }
    
    void handleEvent(const sf::Event& event) override {
        // Gérer les événements spécifiques à l'état d'attaque
    }
    
    bool shouldTransitionTo(const std::string& stateName) override {
        if (stateName == "Idle" || stateName == "Walk") {
            return !isAttacking;
        }
        return false;
    }
    
    std::string getName() const override {
        return "Attack";
    }
}; 