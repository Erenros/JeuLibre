#include "pch.h"
#include "ECS_Manager.h"

ECS_Manager::ECS_Manager() : nextEntityId(0) {
    eventSystem = new EventSystem();
}

ECS_Manager::~ECS_Manager() {
    // 1. D'abord les scripts car ils peuvent d�pendre des composants
    for (auto& pair : entityScripts) {
        for (auto* script : pair.second) {
            if (script) {
                delete script;
                script = nullptr;
            }
        }
        pair.second.clear();
    }
    entityScripts.clear();

    // 2. Les syst�mes ensuite car ils peuvent utiliser les composants
    for (auto* system : m_systems) {
        if (system) {
            delete system;
            system = nullptr;
        }
    }
    m_systems.clear();

    // 3. Les composants
    for (auto& entityComponent : entityComponents) {
        for (auto& component : entityComponent.second) {
            if (component.second) {
                delete component.second;
                component.second = nullptr;
            }
        }
        entityComponent.second.clear();
    }
    entityComponents.clear();

    // 4. Finalement les entit�s
    for (auto entity : entities) {
        if (entity) {
            delete entity;
            entity = nullptr;
        }
    }
    entities.clear();

    // 5. Le syst�me d'�v�nements en dernier
    if (eventSystem) {
        delete eventSystem;
        eventSystem = nullptr;
    }
}


EventSystem* ECS_Manager::getEventSystem()
{
    return eventSystem;
}

Entity* ECS_Manager::createEntity(const std::string& name) {
    Entity* entity = new Entity(name, nextEntityId++);
    entities.push_back(entity);
    return entity;
}

const std::vector<Entity*>& ECS_Manager::getAllEntities() const
{
    return entities;
}

void ECS_Manager::update() {
    // Mise � jour des scripts
    for (auto& pair : entityScripts) {
        for (auto* script : pair.second) {
            if (script) {
                script->update();
            }
        }
    }
    // Mise � jour des syst�mes
    for (auto* system : m_systems) {
        if (system) {
            system->update();
        }
    }
}