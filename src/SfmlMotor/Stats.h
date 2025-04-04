#pragma once
#include "Component.h"

class Stats : public Component {
public:
    Stats() = default;
    virtual ~Stats() = default;

    std::string GetComponentName() const override { return "Stats"; }

};
