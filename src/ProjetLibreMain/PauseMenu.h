#pragma once
#include "Script.h"
#include <SFML/Graphics.hpp>

class PlayButtonScript : public Script
{
public:
    PlayButtonScript();
    void start() override;
    void update() override;
    void draw(sf::RenderWindow& window);
    void onClick();

private:
    sf::RectangleShape buttonShape;
    sf::Text buttonText;
    sf::Font font;
    bool wasMousePressed;

    bool isMouseOverButton() const;
    void startGame();
};
