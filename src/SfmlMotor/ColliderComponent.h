#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>

class ColliderComponent : public Component {
private:
    sf::FloatRect boundingBox;

public:
    ColliderComponent(float x, float y, float width, float height)
        : boundingBox(x, y, width, height) {}

    virtual ~ColliderComponent() = default;

    virtual std::string GetComponentName() const override {
        return "ColliderComponent";
    }

    void setPosition(float x, float y) {
        boundingBox.left = x;
        boundingBox.top = y;
    }

    const sf::FloatRect& getBoundingBox() const {
        return boundingBox;
    }

    bool isCollidingWith(const ColliderComponent& other) const {
        return boundingBox.intersects(other.getBoundingBox());
    }
};
