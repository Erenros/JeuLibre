#pragma once
#include "Script.h"
#include <SFML/Graphics.hpp>
#include "SettingsMenu.h"

class ParamButtonScript : public Script
{
public:
    ParamButtonScript();
    void start() override;
    void update() override;
    void onClick();

private:
    sf::RectangleShape buttonShape;
    sf::Text buttonText;
    sf::Font font;
    bool wasMousePressed;
    SettingsMenu* settingsMenu;

    bool isMouseOverButton() const;
    void openSettingsMenu();
};
