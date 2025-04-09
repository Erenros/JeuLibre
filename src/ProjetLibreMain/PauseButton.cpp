#include "PauseMenu.h"
#include "GameState.h"
#include <iostream>

extern GameState currentGameState;

PauseMenu::PauseMenu() : visible(false)
{
}

void PauseMenu::start()
{
    // Load font
    if (!font.loadFromFile("font/light-arial.ttf"))
    {
        std::cerr << "Error: Could not load font 'font/light-arial.ttf'" << std::endl;
    }

    // Set up background
    background.setSize(sf::Vector2f(400, 300));
    background.setFillColor(sf::Color(0, 0, 0, 150)); // Semi-transparent black
    background.setPosition(200, 150);

    // Initialize buttons
    resumeButton.start();
    mainMenuButton.start();
}

void PauseMenu::update()
{
    if (!visible) return;

    // Update buttons
    resumeButton.update();
    mainMenuButton.update();
}

void PauseMenu::draw(sf::RenderWindow& window)
{
    if (visible)
    {
        window.draw(background);

        // Draw buttons
        resumeButton.draw(window);
        mainMenuButton.draw(window);
    }
}

void PauseMenu::setVisible(bool visible)
{
    this->visible = visible;
}
