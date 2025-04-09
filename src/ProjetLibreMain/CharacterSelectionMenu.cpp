#include "CharacterSelectionMenu.h"
#include "GameState.h"
#include <iostream>

CharacterSelectionMenu::CharacterSelectionMenu() : visible(false)
{
}

void CharacterSelectionMenu::start()
{
    // Load font
    if (!font.loadFromFile("font/light-arial.ttf"))
    {
        std::cerr << "Error: Could not load font 'font/light-arial.ttf'" << std::endl;
    }

    // Set up background
    background.setSize(sf::Vector2f(600, 400));
    background.setFillColor(sf::Color::Black);
    background.setPosition(100, 100);

    // Initialize buttons
    knightButton.start();
    wizardButton.start();
    createCharacterButton.start();
}

void CharacterSelectionMenu::update()
{
    if (!visible) return;

    // Update buttons
    knightButton.update();
    wizardButton.update();
    createCharacterButton.update();
}

void CharacterSelectionMenu::draw(sf::RenderWindow& window)
{
    if (visible)
    {
        window.draw(background);

        // Draw buttons
        knightButton.draw(window);
        wizardButton.draw(window);
        createCharacterButton.draw(window);
    }
}

void CharacterSelectionMenu::setVisible(bool visible)
{
    this->visible = visible;
}
