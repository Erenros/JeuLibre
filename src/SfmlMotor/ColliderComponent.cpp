#include "pch.h"
#include "ColliderComponent.h"

ColliderComponent::ColliderComponent()
    : boundingBox({ 0.f, 0.f }, { 0.f, 0.f }) {
}

ColliderComponent::ColliderComponent(float x, float y, float width, float height)
    : boundingBox({ x, y }, { width, height }), mode(CollisionMode::AABB), colorDataLoaded(false) {
}

std::string ColliderComponent::GetComponentName() const {
    return "ColliderComponent";
}

void ColliderComponent::setPosition(float x, float y) {
    boundingBox.position = { x, y };
}

void ColliderComponent::updateFromSprite(const sf::Sprite& sprite) {
    setBoundingBox(sprite.getGlobalBounds());
}

sf::Vector2f ColliderComponent::getPosition() const {
    return position;
}

sf::Vector2f ColliderComponent::getSize() const {
    return size;
}

void ColliderComponent::setBoundingBox(const sf::FloatRect& rect) {
    boundingBox = rect;
}

const sf::FloatRect& ColliderComponent::getBoundingBox() const {
    return boundingBox;
}

void ColliderComponent::setCollisionMode(CollisionMode newMode) {
    mode = newMode;
}

bool ColliderComponent::loadColorCollisionDataFromTexture(const sf::Texture& texture, const std::vector<sf::Color>& colors) {
    collisionImage = texture.copyToImage();
    if (collisionImage.getSize().x == 0 || collisionImage.getSize().y == 0) {
        std::cerr << "Erreur : L'image extraite de la texture est vide." << std::endl;
        return false;
    }
    allowedColors = colors;
    colorDataLoaded = true;
    return true;
}

bool ColliderComponent::isCollidingWith(const ColliderComponent& other) const {
    if (mode == CollisionMode::AABB || !colorDataLoaded) {
        return aabbIntersects(boundingBox, other.getBoundingBox());
    }
    else if (mode == CollisionMode::ColorBased) {
        return isCollidingWithColor(other.getBoundingBox());
    }
    return false;
}

bool ColliderComponent::aabbIntersects(const sf::FloatRect& a, const sf::FloatRect& b) const {
    return (a.position.x < b.position.x + b.size.x &&
        a.position.x + a.size.x > b.position.x &&
        a.position.y < b.position.y + b.size.y &&
        a.position.y + a.size.y > b.position.y);
}

bool ColliderComponent::isCollidingWithColor(const sf::FloatRect& targetRect) const {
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

