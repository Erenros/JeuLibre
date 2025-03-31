#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class AnimationComponent : public Component {
private:
    std::vector<sf::IntRect> frames;
    float frameTime;
    float accumulator;
    size_t currentFrameIndex;
    sf::IntRect currentFrame;

public:
    AnimationComponent(const std::vector<sf::IntRect>& frames, float frameTime)
        : frames(frames), frameTime(frameTime), accumulator(0.f), currentFrameIndex(0)
    {
        if (!frames.empty()) {
            currentFrame = frames[0];
        }
    }

    virtual ~AnimationComponent() = default;

    virtual std::string GetComponentName() const override {
        return "AnimationComponent";
    }

    void update(float deltaTime) {
        if (frames.empty()) return;
        accumulator += deltaTime;
        if (accumulator >= frameTime) {
            accumulator = 0.f;
            currentFrameIndex = (currentFrameIndex + 1) % frames.size();
            currentFrame = frames[currentFrameIndex];
        }
    }

    sf::IntRect getCurrentFrame() const {
        return currentFrame;
    }
};
