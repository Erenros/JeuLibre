#include "pch.h"
#include "Player.h"

Player::Player(std::string name, size_t id, int health) : Entity(name, id), health(health) {}

int Player::getHealth() const { return health; }
