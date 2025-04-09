#include "ProgressBarSprite.h"

ProgressBarSprite::ProgressBarSprite(const std::string& backgroundImage, const std::string& fillImage,
    const sf::Vector2f& position, float maxValue)
    : maxValue(maxValue), currentValue(maxValue) {
    // Charger les textures
    backgroundTexture.loadFromFile(backgroundImage);
    fillTexture.loadFromFile(fillImage);

    // Initialiser les sprites
    backgroundSprite.setTexture(backgroundTexture);
    backgroundSprite.setPosition(position);  // Positionner le fond de la barre

    fillSprite.setTexture(fillTexture);
    fillSprite.setPosition(position);  // Positionner la barre de progression (remplie)
}

void ProgressBarSprite::setValue(float value) {
    currentValue = std::max(0.f, std::min(value, maxValue));  // Assurer que la valeur est dans [0, maxValue]

    // Calculer la largeur de la barre de progression en fonction de la valeur actuelle
    float fillWidth = (currentValue / maxValue) * backgroundTexture.getSize().x;
    fillSprite.setTextureRect(sf::IntRect(0, 0, static_cast<int>(fillWidth), backgroundTexture.getSize().y));
}

void ProgressBarSprite::draw(sf::RenderWindow& window) {
    window.draw(backgroundSprite);  // Dessiner le fond de la barre
    window.draw(fillSprite);        // Dessiner la portion remplie de la barre
}
