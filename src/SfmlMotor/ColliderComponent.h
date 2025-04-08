#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>
#include <string>

enum class CollisionMode {
    AABB,
    ColorBased
};

class ColliderComponent : public Component {
private:
    sf::FloatRect boundingBox;
    CollisionMode mode;

    sf::Image collisionImage;
    std::vector<sf::Color> allowedColors;
    bool colorDataLoaded;

public:

    sf::Vector2f position;
    sf::Vector2f size;

    ColliderComponent()
        : boundingBox({ 0.f, 0.f }, { 0.f, 0.f }) {
    }

    inline ColliderComponent(float x, float y, float width, float height)
        : boundingBox({ x, y }, { width, height }), mode(CollisionMode::AABB), colorDataLoaded(false) {
    }

    inline virtual ~ColliderComponent() = default;

    inline virtual std::string GetComponentName() const override {
        return "ColliderComponent";
    }

    inline void setPosition(float x, float y) {
        boundingBox.position = { x, y };
    }

    inline sf::Vector2f getPosition() const { return position; }

    inline sf::Vector2f getSize() const { return size; }

    inline void setBoundingBox(const sf::FloatRect& rect) {
        boundingBox = rect;
    }

    inline const sf::FloatRect& getBoundingBox() const {
        return boundingBox;
    }

    void setCollisionMode(CollisionMode newMode) {
        mode = newMode;
    }

    bool loadColorCollisionDataFromTexture(const sf::Texture& texture, const std::vector<sf::Color>& colors) {
        collisionImage = texture.copyToImage();
        if (collisionImage.getSize().x == 0 || collisionImage.getSize().y == 0) {
            std::cerr << "Erreur : L'image extraite de la texture est vide." << std::endl;
            return false;
        }
        allowedColors = colors;
        colorDataLoaded = true;
        return true;
    }


    bool isCollidingWith(const ColliderComponent& other) const {
        if (mode == CollisionMode::AABB || !colorDataLoaded) {
            return aabbIntersects(boundingBox, other.getBoundingBox());
        }
        else if (mode == CollisionMode::ColorBased) {
            return isCollidingWithColor(other.getBoundingBox());
        }
        return false;
    }

private:
    bool aabbIntersects(const sf::FloatRect& a, const sf::FloatRect& b) const {
        return (a.position.x < b.position.x + b.size.x &&
            a.position.x + a.size.x > b.position.x &&
            a.position.y < b.position.y + b.size.y &&
            a.position.y + a.size.y > b.position.y);
    }

    bool isCollidingWithColor(const sf::FloatRect& targetRect) const {
        for (unsigned int x = static_cast<unsigned int>(targetRect.position.x);
            x < static_cast<unsigned int>(targetRect.position.x + targetRect.size.x); ++x)
        {
            for (unsigned int y = static_cast<unsigned int>(targetRect.position.y);
                y < static_cast<unsigned int>(targetRect.position.y + targetRect.size.y); ++y)
            {
                if (x < collisionImage.getSize().x && y < collisionImage.getSize().y) {
                    sf::Color pixel = collisionImage.getPixel(sf::Vector2u(x, y));
                    if (pixel.a != 0)
                        return true;
                }
            }
        }
        return false;
    }

};