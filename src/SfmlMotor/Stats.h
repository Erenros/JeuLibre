#pragma once
#include "Component.h"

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
    Stats() : level(1), experience(0), experienceToNextLevel(100), 
              maxHealth(100), currentHealth(100), attack(10), defense(5) {}
    
    virtual ~Stats() = default;
    
    virtual void takeDamage(int damage) = 0;
    
    // Méthodes pour le système de niveau
    int getLevel() const { return level; }
    int getExperience() const { return experience; }
    int getExperienceToNextLevel() const { return experienceToNextLevel; }
    int getMaxHealth() const { return maxHealth; }
    int getCurrentHealth() const { return currentHealth; }
    int getAttack() const { return attack; }
    int getDefense() const { return defense; }
    
    void addExperience(int exp) {
        experience += exp;
        checkLevelUp();
    }
    
    void checkLevelUp() {
        while (experience >= experienceToNextLevel) {
            levelUp();
        }
    }
    
    void levelUp() {
        level++;
        experience -= experienceToNextLevel;
        experienceToNextLevel = calculateNextLevelExperience();
        
        // Amélioration des statistiques
        maxHealth += 10;
        currentHealth = maxHealth;
        attack += 2;
        defense += 1;
        
        // Notification de niveau supérieur
        std::cout << "Niveau supérieur! Niveau " << level << " atteint!" << std::endl;
        std::cout << "Santé: " << currentHealth << "/" << maxHealth << std::endl;
        std::cout << "Attaque: " << attack << std::endl;
        std::cout << "Défense: " << defense << std::endl;
    }
    
    int calculateNextLevelExperience() const {
        // Formule simple pour augmenter l'expérience nécessaire à chaque niveau
        return 100 + (level * 50);
    }
    
    virtual std::string GetComponentName() const override {
        return "Stats";
    }
};
