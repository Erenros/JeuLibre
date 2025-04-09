#include "KnightButtonScript.h"
#include "GameState.h"
#include <SFML/Window/Mouse.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <iostream>

KnightButtonScript::KnightButtonScript() : wasMousePressed(false)
{
}

void KnightButtonScript::start()
{
    // Load font
    if (!font.loadFromFile("font/light-arial.ttf"))
    {
        std::cerr << "Error: Could not load font 'font/light-arial.ttf'" << std::endl;
    }

    // Set up button shape
    buttonShape.setSize(sf::Vector2f(150, 50));
    buttonShape.setFillColor(sf::Color::Red);
    buttonShape.setPosition(100, 200); // Position the button

    // Set up button text
    buttonText.setFont(font);
    buttonText.setString("Knight");
    buttonText.setCharacterSize(24);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setPosition(120, 210); // Position the text within the button
}

void KnightButtonScript::update()
{
    // Check for mouse hover
    if (isMouseOverButton())
    {
        buttonShape.setFillColor(sf::Color::DarkRed);
    }
    else
    {
        buttonShape.setFillColor(sf::Color::Red);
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

void KnightButtonScript::draw(sf::RenderWindow& window)
{
    window.draw(buttonShape);
    window.draw(buttonText);
}

void KnightButtonScript::onClick()
{
    selectKnightClass();
}

bool KnightButtonScript::isMouseOverButton() const
{
    auto mousePos = sf::Mouse::getPosition(*attachedEntity->getWindow());
    auto buttonPos = buttonShape.getPosition();
    auto buttonSize = buttonShape.getSize();

    return mousePos.x >= buttonPos.x && mousePos.x <= buttonPos.x + buttonSize.x &&
           mousePos.y >= buttonPos.y && mousePos.y <= buttonPos.y + buttonSize.y;
}

void KnightButtonScript::selectKnightClass()
{
    std::cout << "Knight class selected!" << std::endl;
    selectedClass = "Knight"; // Update the shared state
}
