#pragma once
#include "Stats.h"

class Damage : public Stats {
private:
    int value;  // Dégâts

public:
    Damage(int value);

    void SetValue(int v);
    int GetValue() const;

    // Renvoie le nom du composant
    std::string GetComponentName() const override;
};
