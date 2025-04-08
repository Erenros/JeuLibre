#pragma once
#include <SFML/Graphics.hpp>
#include "Component.h"
#include "AnimationComponent.h"
#include <memory>
#include <iostream>

class SpriteComponent : public Component {
private:
    sf::Sprite sprite;
    std::shared_ptr<AnimationComponent> animation;
    sf::Texture defaultTexture;

public:
    SpriteComponent() : Component(), animation(nullptr), defaultTexture(), sprite(defaultTexture) {
        // Créer une texture par défaut de 1x1 pixel
        sf::Image image({1, 1}, sf::Color::White);
        defaultTexture.loadFromImage(image);
        std::cout << "SpriteComponent créé" << std::endl;
    }

    virtual ~SpriteComponent() {
        std::cout << "SpriteComponent détruit" << std::endl;
    }

    virtual std::string GetComponentName() const override {
        return "SpriteComponent";
    }

    void setTexture(const sf::Texture& texture, bool mustChangeRect = false) {
        sprite.setTexture(texture, mustChangeRect);
        std::cout << "Texture appliquée au sprite" << std::endl;
    }

    void setPosition(float x, float y) {
        sprite.setPosition(sf::Vector2f(x, y));
    }

    void setScale(float x, float y) {
        sprite.setScale({ x, y });
    }

    void setAnimation(std::shared_ptr<AnimationComponent> newAnimation) {
        animation = newAnimation;
        if (animation) {
            sprite.setTextureRect(animation->getCurrentFrame());
            std::cout << "Animation appliquée au sprite" << std::endl;
        }
    }

    void update(float deltaTime) {
        if (animation) {
            animation->update(deltaTime);
            sprite.setTextureRect(animation->getCurrentFrame());
        }
    }

    const sf::Sprite& getSprite() const {
        return sprite;
    }

    sf::Sprite& getSprite() {
        return sprite;
    }
};