#pragma once
#include "Entity.h"
#include "ECS_Manager.h"
#include <SFML/Window/Event.hpp>

class State {
protected:
    Entity* entity;
    ECS_Manager* ecsManager;

public:
    State(Entity* entity, ECS_Manager* ecsManager) 
        : entity(entity), ecsManager(ecsManager) {}
    
    virtual ~State() = default;
    
    // Méthodes appelées lors des transitions d'états
    virtual void enter() = 0;
    virtual void exit() = 0;
    
    // Méthode appelée à chaque frame pour mettre à jour l'état
    virtual void update(float deltaTime) = 0;
    
    // Méthode pour gérer les événements
    virtual void handleEvent(const sf::Event& event) = 0;
    
    // Méthode pour vérifier si une transition vers un autre état est nécessaire
    virtual bool shouldTransitionTo(const std::string& stateName) = 0;
    
    // Méthode pour obtenir le nom de l'état
    virtual std::string getName() const = 0;
}; 