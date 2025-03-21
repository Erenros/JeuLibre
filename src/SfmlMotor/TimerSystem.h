#pragma once
#include "System.h"
#include <chrono>

class TimerSystem : public System {
private:
    std::chrono::steady_clock::time_point startTime;
    float elapsedTime;

public:
    TimerSystem();
    virtual ~TimerSystem();

    void start() override;

    void update() override;

    float getElapsedTime() const;
};
