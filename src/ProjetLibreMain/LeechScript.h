#pragma once
#include <SFML/Graphics.hpp>
#include "PlayButtonScript.h"
#include "ExitButtonScript.h"
#include "SettingsMenu.h"

class MainMenu
{
public:
    MainMenu();
    void start();
    void update();
    void draw(sf::RenderWindow& window);
    void setVisible(bool visible);

private:
    bool visible;
    sf::RectangleShape background;
    sf::Font font;

    // Buttons
    PlayButtonScript playButton;
    ExitButtonScript exitButton;
    SettingsMenu settingsMenu;

    void startGame();
    void openSettings();
    void exitGame();
};
