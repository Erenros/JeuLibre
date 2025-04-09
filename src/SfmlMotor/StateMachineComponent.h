#pragma once

#include "Component.h"
#include "StateMachine.h"
#include <memory>
#include <SFML/Window/Event.hpp>

class StateMachineComponent : public Component {
private:
    std::unique_ptr<StateMachine> stateMachine;

public:
    StateMachineComponent();
    virtual ~StateMachineComponent();

    virtual std::string GetComponentName() const override;

    // Initialiser la machine à états
    void initialize(Entity* entity, ECS_Manager* ecsManager, const std::string& initialStateName = "");

    // Ajouter un état à la machine (template à définir ici)
    template<typename T>
    void addState(const std::string& stateName) {
        if (stateMachine) {
            stateMachine->addState<T>(stateName);
        }
    }

    // Définir l'état initial
    void setInitialState(const std::string& stateName);

    // Initialiser la machine à états (démarrage)
    void start();

    // Mettre à jour l'état actuel
    void update(float deltaTime);

    // Gérer les événements
    void handleEvent(const sf::Event& event);

    // Changer d'état
    void changeState(const std::string& stateName);

    // Obtenir l'état actuel
    std::shared_ptr<State> getCurrentState() const;

    // Obtenir le nom de l'état actuel
    std::string getCurrentStateName() const;

    // Obtenir la machine à états
    StateMachine* getStateMachine() const;
};
