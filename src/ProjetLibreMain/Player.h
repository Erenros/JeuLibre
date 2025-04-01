#pragma once
#include "Entity.h"

class Player : public Entity {
private:
    int health;

public:
    Player(std::string name, size_t id, int health);
    int getHealth() const;
};

