#pragma once
#include "State.h"
#include <unordered_map>
#include <string>
#include <memory>
#include <SFML/Window/Event.hpp>

class StateMachine {
private:
    Entity* entity;
    ECS_Manager* ecsManager;
    std::unordered_map<std::string, std::shared_ptr<State>> states;
    std::shared_ptr<State> currentState;
    std::string initialStateName;

public:
    StateMachine(Entity* entity, ECS_Manager* ecsManager, const std::string& initialStateName = "")
        : entity(entity), ecsManager(ecsManager), initialStateName(initialStateName) {}
    
    ~StateMachine() = default;
    
    // Ajouter un état à la machine
    template<typename T>
    void addState(const std::string& stateName) {
        static_assert(std::is_base_of<State, T>::value, "T must inherit from State");
        states[stateName] = std::make_shared<T>(entity, ecsManager);
    }
    
    // Définir l'état initial
    void setInitialState(const std::string& stateName) {
        if (states.find(stateName) != states.end()) {
            initialStateName = stateName;
        }
    }
    
    // Initialiser la machine à états
    void initialize() {
        if (!initialStateName.empty() && states.find(initialStateName) != states.end()) {
            currentState = states[initialStateName];
            currentState->enter();
        }
    }
    
    // Mettre à jour l'état actuel
    void update(float deltaTime) {
        if (currentState) {
            currentState->update(deltaTime);
            
            // Vérifier les transitions possibles
            for (const auto& pair : states) {
                if (pair.first != currentState->getName() && 
                    currentState->shouldTransitionTo(pair.first)) {
                    changeState(pair.first);
                    break;
                }
            }
        }
    }
    
    // Gérer les événements
    void handleEvent(const sf::Event& event) {
        if (currentState) {
            currentState->handleEvent(event);
        }
    }
    
    // Changer d'état
    void changeState(const std::string& stateName) {
        if (states.find(stateName) != states.end()) {
            if (currentState) {
                currentState->exit();
            }
            
            currentState = states[stateName];
            currentState->enter();
        }
    }
    
    // Obtenir l'état actuel
    std::shared_ptr<State> getCurrentState() const {
        return currentState;
    }
    
    // Obtenir le nom de l'état actuel
    std::string getCurrentStateName() const {
        return currentState ? currentState->getName() : "";
    }
}; 