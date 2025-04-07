#include "pch.h"
#include "Life.h"

Life::Life(int value) : value(value) {}

void Life::SetValue(int v) {
    value = v;
}

int Life::GetValue() const {
    return value;
}

void Life::takeDamage(int damage) {
    value = std::max(0, value - damage);
}

std::string Life::GetComponentName() const {
    return "Life";
}

