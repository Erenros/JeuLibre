#pragma once
#include "Component.h"
#include "StateMachine.h"
#include <memory>

class StateMachineComponent : public Component {
private:
    std::unique_ptr<StateMachine> stateMachine;

public:
    StateMachineComponent() = default;
    
    virtual ~StateMachineComponent() = default;
    
    virtual std::string GetComponentName() const override {
        return "StateMachineComponent";
    }
    
    // Initialiser la machine à états
    void initialize(Entity* entity, ECS_Manager* ecsManager, const std::string& initialStateName = "") {
        stateMachine = std::make_unique<StateMachine>(entity, ecsManager, initialStateName);
    }
    
    // Ajouter un état à la machine
    template<typename T>
    void addState(const std::string& stateName) {
        if (stateMachine) {
            stateMachine->addState<T>(stateName);
        }
    }
    
    // Définir l'état initial
    void setInitialState(const std::string& stateName) {
        if (stateMachine) {
            stateMachine->setInitialState(stateName);
        }
    }
    
    // Initialiser la machine à états
    void start() {
        if (stateMachine) {
            stateMachine->initialize();
        }
    }
    
    // Mettre à jour l'état actuel
    void update(float deltaTime) {
        if (stateMachine) {
            stateMachine->update(deltaTime);
        }
    }
    
    // Gérer les événements
    void handleEvent(const sf::Event& event) {
        if (stateMachine) {
            stateMachine->handleEvent(event);
        }
    }
    
    // Changer d'état
    void changeState(const std::string& stateName) {
        if (stateMachine) {
            stateMachine->changeState(stateName);
        }
    }
    
    // Obtenir l'état actuel
    std::shared_ptr<State> getCurrentState() const {
        return stateMachine ? stateMachine->getCurrentState() : nullptr;
    }
    
    // Obtenir le nom de l'état actuel
    std::string getCurrentStateName() const {
        return stateMachine ? stateMachine->getCurrentStateName() : "";
    }
    
    // Obtenir la machine à états
    StateMachine* getStateMachine() const {
        return stateMachine.get();
    }
}; 