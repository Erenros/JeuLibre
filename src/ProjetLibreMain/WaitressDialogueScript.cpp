#include "WizardButtonScript.h"
#include "GameState.h"
#include <SFML/Window/Mouse.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <iostream>

WizardButtonScript::WizardButtonScript() : wasMousePressed(false)
{
}

void WizardButtonScript::start()
{
    // Load font
    if (!font.loadFromFile("font/light-arial.ttf"))
    {
        std::cerr << "Error: Could not load font 'font/light-arial.ttf'" << std::endl;
    }

    // Set up button shape
    buttonShape.setSize(sf::Vector2f(150, 50));
    buttonShape.setFillColor(sf::Color::Blue);
    buttonShape.setPosition(100, 300); // Position the button

    // Set up button text
    buttonText.setFont(font);
    buttonText.setString("Wizard");
    buttonText.setCharacterSize(24);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setPosition(120, 310); // Position the text within the button
}

void WizardButtonScript::update()
{
    // Check for mouse hover
    if (isMouseOverButton())
    {
        buttonShape.setFillColor(sf::Color::Cyan);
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

void WizardButtonScript::draw(sf::RenderWindow& window)
{
    window.draw(buttonShape);
    window.draw(buttonText);
}

void WizardButtonScript::onClick()
{
    selectWizardClass();
}

bool WizardButtonScript::isMouseOverButton() const
{
    auto mousePos = sf::Mouse::getPosition(*attachedEntity->getWindow());
    auto buttonPos = buttonShape.getPosition();
    auto buttonSize = buttonShape.getSize();

    return mousePos.x >= buttonPos.x && mousePos.x <= buttonPos.x + buttonSize.x &&
           mousePos.y >= buttonPos.y && mousePos.y <= buttonPos.y + buttonSize.y;
}

void WizardButtonScript::selectWizardClass()
{
    std::cout << "Wizard class selected!" << std::endl;
    selectedClass = "Wizard"; // Update the shared state
}
