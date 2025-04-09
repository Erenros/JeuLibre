#pragma once

#include "Component.h"
#include <string>
#include <iostream>

class Stats : public Component {
protected:
    int level;
    int experience;
    int experienceToNextLevel;
    int maxHealth;
    int currentHealth;
    int attack;
    int defense;

public:
    Stats();
    virtual ~Stats() = default;

    // Méthode pure, à implémenter dans les classes dérivées
    virtual void takeDamage(int damage) = 0;

    // Getters pour les statistiques
    int getLevel() const;
    int getExperience() const;
    int getExperienceToNextLevel() const;
    int getMaxHealth() const;
    int getCurrentHealth() const;
    int getAttack() const;
    int getDefense() const;

    // Méthodes de gestion de l'expérience et du niveau
    void addExperience(int exp);
    void checkLevelUp();
    void levelUp();
    int calculateNextLevelExperience() const;

    // Surcharge de la méthode de Component
    virtual std::string GetComponentName() const override;
};
