#pragma once
#include <SFML/Graphics.hpp>

class ProgressBarSprite {
private:
    sf::Texture backgroundTexture;  // Texture pour le fond de la barre (ex: image de la barre vide)
    sf::Texture fillTexture;        // Texture pour la partie remplie de la barre (ex: image de la barre remplie)
    sf::Sprite backgroundSprite;    // Sprite pour le fond de la barre
    sf::Sprite fillSprite;          // Sprite pour la partie remplie de la barre

    float maxValue;                 // Valeur maximale de la barre (par exemple, 100 pour la vie maximale)
    float currentValue;             // Valeur actuelle de la barre (par exemple, 50 pour la vie actuelle)

public:
    ProgressBarSprite(const std::string& backgroundImage, const std::string& fillImage,
        const sf::Vector2f& position, float maxValue);

    void setValue(float value);  // Mettre à jour la valeur de la barre
    void draw(sf::RenderWindow& window);  // Dessiner la barre sur la fenêtre
};
