#include "pch.h"
#include "Life.h"
#include <algorithm>

Life::Life(int value) : value(value) {
    // Initialiser les statistiques de base
    maxHealth = value;
    currentHealth = value;
}

void Life::SetValue(int v) {
    value = v;
    maxHealth = v;
    currentHealth = v;
}

int Life::GetValue() const {
    return currentHealth;
}

void Life::takeDamage(int damage) {
    // Appliquer la défense pour réduire les dégâts
    int actualDamage = std::max(1, damage - defense);
    currentHealth = std::max(0, currentHealth - actualDamage);
    value = currentHealth; // Mettre à jour la valeur pour la compatibilité
}

void Life::heal(int amount) {
    currentHealth = std::min(maxHealth, currentHealth + amount);
    value = currentHealth; // Mettre à jour la valeur pour la compatibilité
}

std::string Life::GetComponentName() const {
    return "Life";
}

