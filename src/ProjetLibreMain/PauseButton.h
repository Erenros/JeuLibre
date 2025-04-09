#pragma once
#include <SFML/Graphics.hpp>
#include "PlayButtonScript.h"
#include "ExitButtonScript.h"

class PauseMenu
{
public:
    PauseMenu();
    void start();
    void update();
    void draw(sf::RenderWindow& window);
    void setVisible(bool visible);

private:
    bool visible;
    sf::RectangleShape background;
    sf::Font font;

    // Buttons
    PlayButtonScript resumeButton;
    ExitButtonScript mainMenuButton;
};
