#include "CreateCharacterButtonScript.h"
#include "GameState.h"
#include <SFML/Window/Mouse.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <iostream>

CreateCharacterButtonScript::CreateCharacterButtonScript() : wasMousePressed(false)
{
}

void CreateCharacterButtonScript::start()
{
    // Load font
    if (!font.loadFromFile("font/light-arial.ttf"))
    {
        std::cerr << "Error: Could not load font 'font/light-arial.ttf'" << std::endl;
    }

    // Set up button shape
    buttonShape.setSize(sf::Vector2f(200, 50));
    buttonShape.setFillColor(sf::Color::Green);
    buttonShape.setPosition(100, 400); // Position the button

    // Set up button text
    buttonText.setFont(font);
    buttonText.setString("Create Character");
    buttonText.setCharacterSize(24);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setPosition(110, 410); // Position the text within the button
}

void CreateCharacterButtonScript::update()
{
    // Check for mouse hover
    if (isMouseOverButton())
    {
        buttonShape.setFillColor(sf::Color::Yellow);
    }
    else
    {
        buttonShape.setFillColor(sf::Color::Green);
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

void CreateCharacterButtonScript::draw(sf::RenderWindow& window)
{
    window.draw(buttonShape);
    window.draw(buttonText);
}

void CreateCharacterButtonScript::onClick()
{
    createCharacter();
}

bool CreateCharacterButtonScript::isMouseOverButton() const
{
    auto mousePos = sf::Mouse::getPosition(*attachedEntity->getWindow());
    auto buttonPos = buttonShape.getPosition();
    auto buttonSize = buttonShape.getSize();

    return mousePos.x >= buttonPos.x && mousePos.x <= buttonPos.x + buttonSize.x &&
           mousePos.y >= buttonPos.y && mousePos.y <= buttonPos.y + buttonSize.y;
}

void CreateCharacterButtonScript::createCharacter()
{
    if (selectedClass == "Knight")
    {
        std::cout << "Creating a Knight character!" << std::endl;
        // Implement Knight character creation logic here
    }
    else if (selectedClass == "Wizard")
    {
        std::cout << "Creating a Wizard character!" << std::endl;
        // Implement Wizard character creation logic here
    }
    else
    {
        std::cout << "No class selected! Please select a class first." << std::endl;
    }
}
