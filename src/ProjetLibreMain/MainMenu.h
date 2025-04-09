#pragma once
#include "Script.h"
#include <SFML/Graphics.hpp>
#include "MainMenu.h"

class MainMenuButtonScript : public Script
{
public:
    MainMenuButtonScript();
    void start() override;
    void update() override;
    void onClick();

private:
    sf::RectangleShape buttonShape;
    sf::Text buttonText;
    sf::Font font;
    bool wasMousePressed;
    MainMenu* mainMenu;

    bool isMouseOverButton() const;
    void openMainMenu();
};
