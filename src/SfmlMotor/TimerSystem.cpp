#include "pch.h"
#include "TimerSystem.h"
#include <iostream>

TimerSystem::TimerSystem() : elapsedTime(0.0f) {}

TimerSystem::~TimerSystem() {}

void TimerSystem::start() {
    startTime = std::chrono::steady_clock::now();
    elapsedTime = 0.0f;
}

void TimerSystem::update() {
    auto now = std::chrono::steady_clock::now();
    std::chrono::duration<float> diff = now - startTime;
    elapsedTime = diff.count();
    std::cout << "Temps écoulé: " << elapsedTime << " secondes" << std::endl;
}

float TimerSystem::getElapsedTime() const {
    return elapsedTime;
}

