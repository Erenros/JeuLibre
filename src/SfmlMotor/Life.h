#pragma once
#include "Stats.h"

class Life : public Stats {
private:
    int value;

public:
    Life(int value);

    void SetValue(int v);
    int GetValue() const;

    std::string GetComponentName() const override;
};
