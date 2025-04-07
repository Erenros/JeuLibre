#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>
#include <string>

class ColliderComponent : public Component {
private:
    sf::FloatRect boundingBox;

public:
    // Constructeur par défaut
    ColliderComponent() : boundingBox() {
        boundingBox.position = { 0.f, 0.f };
        boundingBox.size = { 1.f, 1.f };
    }
    
    // Constructeur avec paramètres
    inline ColliderComponent(float x, float y, float width, float height) : boundingBox() {
        boundingBox.position = { x, y };
        boundingBox.size = { width, height };
    }

    inline virtual ~ColliderComponent() = default;

    inline virtual std::string GetComponentName() const override {
        return "ColliderComponent";
    }

    inline void setPosition(float x, float y) {
        boundingBox.position = { x, y };
    }

    inline const sf::FloatRect& getBoundingBox() const {
        return boundingBox;
    }

    inline bool isCollidingWith(const ColliderComponent& other) const {
        const sf::FloatRect& a = boundingBox;
        const sf::FloatRect& b = other.getBoundingBox();

        return (a.position.x < b.position.x + b.size.x &&
            a.position.x + a.size.x > b.position.x &&
            a.position.y < b.position.y + b.size.y &&
            a.position.y + a.size.y > b.position.y);
    }
};
