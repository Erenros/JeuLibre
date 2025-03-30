#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>

class CameraComponent : public Component {
private:
    sf::View view;
    Entity* targetEntity;
    sf::Vector2f offset;

public:
    CameraComponent(float width, float height)
        : targetEntity(nullptr), offset(0.f, 0.f) {
        view.setSize(width, height);
        view.setCenter(width / 2.f, height / 2.f);
    }

    virtual ~CameraComponent() = default;

    std::string GetComponentName() const override {
        return "CameraComponent";
    }

    void setTarget(Entity* entity) {
        targetEntity = entity;
    }

    Entity* getTarget() const {
        return targetEntity;
    }

    sf::View& getView() {
        return view;
    }

    void setOffset(float x, float y) {
        offset = sf::Vector2f(x, y);
    }

    sf::Vector2f getOffset() const {
        return offset;
    }
};
