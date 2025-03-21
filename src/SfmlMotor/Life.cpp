#include "pch.h"
#include "Life.h"

Life::Life(int value) : value(value) {}

void Life::SetValue(int v) {
    value = v;
}

int Life::GetValue() const {
    return value;
}

std::string Life::GetComponentName() const {
    return "Life";
}

