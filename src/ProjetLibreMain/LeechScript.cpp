#include "MainMenu.h"
#include "GameState.h"
#include <iostream>

extern GameState currentGameState;

MainMenu::MainMenu() : visible(false)
{
}

void MainMenu::start()
{
    // Load font
    if (!font.loadFromFile("font/light-arial.ttf"))
    {
        std::cerr << "Error: Could not load font 'font/light-arial.ttf'" << std::endl;
    }

    // Set up background
    background.setSize(sf::Vector2f(300, 400));
    background.setFillColor(sf::Color::Black);
    background.setPosition(50, 50); // Position the menu at the center

    // Initialize buttons
    playButton.start();
    exitButton.start();
    settingsMenu.start();
}

void MainMenu::update()
{
    if (!visible) return;

    // Update buttons
    playButton.update();
    exitButton.update();
    settingsMenu.update();
}

void MainMenu::draw(sf::RenderWindow& window)
{
    if (visible)
    {
        window.draw(background);

        // Draw buttons
        playButton.draw(window);
        exitButton.draw(window);
        settingsMenu.draw(window);
    }
}

void MainMenu::setVisible(bool visible)
{
    this->visible = visible;
}

void MainMenu::startGame()
{
    std::cout << "Transitioning to character selection..." << std::endl;
    currentGameState = GameState::CharacterSelectionMenu; // Transition to character selection
    setVisible(false);
}

void MainMenu::openSettings()
{
    std::cout << "Opening settings..." << std::endl;
    settingsMenu.setVisible(true);
}

void MainMenu::exitGame()
{
    std::cout << "Exiting the game..." << std::endl;
    exit(0);
}