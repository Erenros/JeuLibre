#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include "Component.h"

class AnimationComponent : public Component {
private:
    std::vector<sf::IntRect> frames;
    float timeBetweenFrames;
    float elapsedTime;
    int currentFrameIndex;
    static int instanceCount;
    int instanceId;

public:
    AnimationComponent(const std::vector<sf::IntRect>& frames, float timeBetweenFrames = 0.1f) 
        : Component(), frames(frames), timeBetweenFrames(timeBetweenFrames), elapsedTime(0.0f), currentFrameIndex(0) {
        instanceId = ++instanceCount;
        if (!frames.empty()) {
            std::cout << "Animation " << instanceId << " creee avec " << frames.size() << " frames" << std::endl;
        }
    }

    ~AnimationComponent() {
        std::cout << "Animation " << instanceId << " detruite" << std::endl;
    }

    void update(float deltaTime) {
        elapsedTime += deltaTime;
        if (elapsedTime >= timeBetweenFrames) {
            int oldFrame = currentFrameIndex;
            currentFrameIndex = (currentFrameIndex + 1) % frames.size();
            elapsedTime = 0.0f;
            //std::cout << "Animation " << instanceId << " : frame " << oldFrame << " -> " << currentFrameIndex << std::endl;
        }
    }

    const sf::IntRect& getCurrentFrame() const {
        return frames[currentFrameIndex];
    }

    void reset() {
        currentFrameIndex = 0;
        elapsedTime = 0.0f;
    }

    void setFrames(const std::vector<sf::IntRect>& newFrames) {
        frames = newFrames;
        currentFrameIndex = 0;
        elapsedTime = 0.0f;
        std::cout << "Animation " << instanceId << " : frames mises a jour avec " << frames.size() << " nouvelles frames" << std::endl;
    }

    virtual std::string GetComponentName() const override {
        return "AnimationComponent";
    }
};
