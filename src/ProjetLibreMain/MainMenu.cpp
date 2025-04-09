#include "MainMenuButtonScript.h"
#include <SFML/Window/Mouse.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <iostream>

MainMenuButtonScript::MainMenuButtonScript() : wasMousePressed(false), mainMenu(nullptr)
{
}

void MainMenuButtonScript::start()
{
    // Load font
    if (!font.loadFromFile("font/light-arial.ttf"))
    {
        std::cerr << "Error: Could not load font 'font/light-arial.ttf'" << std::endl;
    }

    // Set up button shape
    buttonShape.setSize(sf::Vector2f(100, 50));
    buttonShape.setFillColor(sf::Color::Blue);
    buttonShape.setPosition(10, 10); // Position the button at the top-left corner

    // Set up button text
    buttonText.setFont(font);
    buttonText.setString("Main Menu");
    buttonText.setCharacterSize(24);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setPosition(20, 20); // Position the text within the button
}

void MainMenuButtonScript::update()
{
    // Check for mouse hover
    if (isMouseOverButton())
    {
        buttonShape.setFillColor(sf::Color::Green);
    }
    else
    {
        buttonShape.setFillColor(sf::Color::Blue);
    }

    // Check for mouse click
    if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
    {
        if (!wasMousePressed && isMouseOverButton())
        {
            onClick();
            wasMousePressed = true;
        }
    }
    else
    {
        wasMousePressed = false;
    }
}

void MainMenuButtonScript::onClick()
{
    openMainMenu();
}

bool MainMenuButtonScript::isMouseOverButton() const
{
    // Assuming you have access to the window object
    auto mousePos = sf::Mouse::getPosition(*attachedEntity->getWindow());
    auto buttonPos = buttonShape.getPosition();
    auto buttonSize = buttonShape.getSize();

    return mousePos.x >= buttonPos.x && mousePos.x <= buttonPos.x + buttonSize.x &&
           mousePos.y >= buttonPos.y && mousePos.y <= buttonPos.y + buttonSize.y;
}

void MainMenuButtonScript::openMainMenu()
{
    if (!mainMenu)
    {
        mainMenu = new MainMenu();
        mainMenu->start();
    }
    mainMenu->setVisible(true);
}
