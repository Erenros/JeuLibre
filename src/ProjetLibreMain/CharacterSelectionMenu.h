#pragma once
#include <SFML/Graphics.hpp>
#include "KnightButtonScript.h"
#include "WizardButtonScript.h"
#include "CreateCharacterButtonScript.h"

class CharacterSelectionMenu
{
public:
    CharacterSelectionMenu();
    void start();
    void update();
    void draw(sf::RenderWindow& window);
    void setVisible(bool visible);

private:
    bool visible;
    sf::RectangleShape background;
    sf::Font font;

    // Buttons
    KnightButtonScript knightButton;
    WizardButtonScript wizardButton;
    CreateCharacterButtonScript createCharacterButton;
};
