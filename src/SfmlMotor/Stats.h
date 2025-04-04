#pragma once
#include "Component.h"

class Stats : public Component {
public:
    Stats() = default;
    virtual ~Stats() = default;
    
    virtual void takeDamage(int damage) = 0;
    
    virtual std::string GetComponentName() const override {
        return "Stats";
    }
};
