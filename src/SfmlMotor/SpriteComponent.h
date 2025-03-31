#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class SpriteComponent : public Component {
private:
    sf::Texture texture;
    sf::Sprite sprite;

public:
    SpriteComponent(const std::string& textureFile)
        : texture(),
        sprite([this, &textureFile]() -> sf::Sprite {
        if (!texture.loadFromFile(textureFile)) {
            std::cerr << "Erreur: Impossible de charger la texture depuis " << textureFile << std::endl;
        }
        return sf::Sprite(texture);
            }())
    {
    }

    virtual ~SpriteComponent() = default;

    virtual std::string GetComponentName() const override {
        return "SpriteComponent";
    }

    sf::Sprite& getSprite() {
        return sprite;
    }

    void setPosition(float x, float y) {
        sprite.setPosition(sf::Vector2f(x, y));
    }
};
