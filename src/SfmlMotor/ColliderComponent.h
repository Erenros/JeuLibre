#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>
#include <string>

class ColliderComponent : public Component {
private:
    sf::FloatRect boundingBox;

public:
    // Constructeur par défaut
    ColliderComponent() : boundingBox({ 0.f, 0.f }, { 1.f, 1.f }) {
    }
    
    // Constructeur avec paramètres
    inline ColliderComponent(float x, float y, float width, float height)
        : boundingBox({ x, y }, { width, height }) {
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

        float ax2 = a.position.x + a.size.x;
        float ay2 = a.position.y + a.size.y;
        float bx2 = b.position.x + b.size.x;
        float by2 = b.position.y + b.size.y;

        return (a.position.x < bx2 &&
            ax2 > b.position.x &&
            a.position.y < by2 &&
            ay2 > b.position.y);
    }
};
