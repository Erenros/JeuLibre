#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include "AnimationComponent.h"

class SpriteComponent : public Component {
private:
    sf::Texture texture;
    std::optional<sf::Sprite> sprite;

    AnimationComponent* animation = nullptr;

public:
    SpriteComponent() = default;

    SpriteComponent(const std::string& textureFile) {
        setTexture(textureFile);
    }

    virtual ~SpriteComponent() = default;

    virtual std::string GetComponentName() const override {
        return "SpriteComponent";
    }

    sf::Sprite& getSprite() {
        if (!sprite) {
            throw std::runtime_error("Sprite not initialized");
        }
        return sprite.value();
    }

    void setTexture(const std::string& textureFile) {
        if (!texture.loadFromFile(textureFile)) {
            std::cerr << "Erreur: Impossible de charger la texture depuis " << textureFile << std::endl;
            sprite.reset();
        }
        else {
            // Créez le sprite en passant la texture
            texture.setSmooth(true);
            sprite = sf::Sprite(texture);
        }
    }

    void setPosition(float x, float y) {
        if (sprite) {
            sprite->setPosition(sf::Vector2f(x, y));
        }
    }

    void setAnimation(AnimationComponent* anim) {
        animation = anim;
        if (animation && sprite) {
            sprite->setTextureRect(animation->getCurrentFrame());
        }
    }

    void update(float deltaTime) {
        if (animation && sprite) {
            animation->update(deltaTime);
            sprite->setTextureRect(animation->getCurrentFrame());
        }
    }
};