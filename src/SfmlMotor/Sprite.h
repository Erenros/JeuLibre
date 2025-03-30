#pragma once
#include "Component.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include "AnimationSystem.h"

class SpriteComponent : public Component {
private:
    sf::Texture texture;
    sf::Sprite sprite;
    Animation* animation;

public:

    SpriteComponent(const std::string& textureFile)
        : animation(nullptr)
    {
        if (!texture.loadFromFile(textureFile)) {
            std::cerr << "Erreur: Impossible de charger la texture depuis " << textureFile << std::endl;
        }
        sprite.setTexture(texture);
    }

    virtual ~SpriteComponent() = default;

    virtual std::string GetComponentName() const override {
        return "SpriteComponent";
    }

    sf::Sprite& getSprite() {
        return sprite;
    }

    void setAnimation(Animation* anim) {
        animation = anim;
        if (animation && !anim->getCurrentFrame().isEmpty())
            sprite.setTextureRect(animation->getCurrentFrame());
    }

    Animation* getAnimation() const {
        return animation;
    }

    void setPosition(float x, float y) {
        sprite.setPosition(x, y);
    }
};
