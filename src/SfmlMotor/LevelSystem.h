#pragma once
#include "SystemInterface.h"
#include "ECS_Manager.h"
#include <vector>
#include <string>
#include <iostream>

struct Level {
    int levelNumber;
    std::string name;
    std::string description;
};

class LevelSystem : public ISystem {
private:
    ECS_Manager* ecsManager;
    std::vector<Level> levels;
    int currentLevelIndex;

public:
    LevelSystem(ECS_Manager* manager)
        : ecsManager(manager), currentLevelIndex(-1)
    {
        levels.push_back({ 1, "Stage 1", "Bienvenue au niveau 1 !" });
        levels.push_back({ 2, "Stage 2", "Bienvenue au niveau 2 !" });
        levels.push_back({ 3, "Stage 3", "Bienvenue au niveau 3 !" });
    }

    virtual ~LevelSystem() = default;

    virtual void setECSManager(ECS_Manager* manager) override {
        ecsManager = manager;
    }

    virtual void start() override {
        // Initialisation du système de niveaux
    }

    virtual void update() override {
        // Mise à jour du système de niveaux
    }

    virtual void addEntity(Entity* entity) override {
        // Ajout d'une entité au système de niveaux
    }

    void loadLevel(int levelIndex) {
        if (levelIndex < 0 || levelIndex >= static_cast<int>(levels.size())) {
            std::cerr << "Erreur: Niveau invalide !" << std::endl;
            return;
        }
        currentLevelIndex = levelIndex;
        const Level& lvl = levels[levelIndex];
        std::cout << "Chargement du niveau " << lvl.levelNumber
            << " : " << lvl.name << std::endl;
        std::cout << lvl.description << std::endl;
    }

    void nextLevel() {
        if (currentLevelIndex + 1 < static_cast<int>(levels.size())) {
            loadLevel(currentLevelIndex + 1);
        }
        else {
            std::cout << "Dernier niveau atteint." << std::endl;
        }
    }
};
