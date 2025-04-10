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

bool ECS_Manager::destroyEntity(Entity* entity) {
    if (!entity) return false;
    int id = entity->getId();

    // Supprimer les scripts liés à l'entité
    if (entityScripts.find(id) != entityScripts.end()) {
        for (auto* script : entityScripts[id]) {
            if (script) {
                delete script;
                script = nullptr;
            }
        }
        entityScripts.erase(id);
    }

    // Supprimer les composants liés à l'entité
    if (entityComponents.find(id) != entityComponents.end()) {
        for (auto& [type, comp] : entityComponents[id]) {
            if (comp) {
                delete comp;
                comp = nullptr;
            }
        }
        entityComponents.erase(id);
    }

    // Supprimer l'entité de la liste
    auto it = std::find(entities.begin(), entities.end(), entity);
    if (it != entities.end()) {
        delete* it;
        entities.erase(it);
    }
    return true;
}


void ECS_Manager::update() {
    // Mise à jour des scripts
    for (auto& pair : entityScripts) {
        for (auto* script : pair.second) {
            if (script) {
                script->update();
            }
        }
    }
    // Mise à jour des systèmes
    for (auto* system : m_systems) {
        if (system) {
            system->update();
        }
    }

    // Phase de nettoyage : suppression des entités marquées
    std::vector<Entity*> entitiesToRemove;
    for (Entity* entity : entities) {
        auto* destroyComp = getComponent<DestroyComponent>(entity);
        if (destroyComp && destroyComp->isMarked()) {
            entitiesToRemove.push_back(entity);
        }
    }
    for (Entity* entity : entitiesToRemove) {
        destroyEntity(entity);
    }
}
