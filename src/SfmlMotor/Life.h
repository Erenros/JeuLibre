#pragma once
#include "Stats.h"

class Life : public Stats {
private:
    int value; // Garder cette variable pour la compatibilité avec le code existant

public:
    Life(int value);

    void SetValue(int v);
    int GetValue() const;
    void takeDamage(int damage) override;

    std::string GetComponentName() const override;
    
    // Méthode pour soigner le joueur
    void heal(int amount);
};
