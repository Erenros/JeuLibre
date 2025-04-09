#pragma once
#include "Script.h"
#include <SFML/Graphics.hpp>

class KnightButtonScript : public Script
{
public:
    KnightButtonScript();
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
    void selectKnightClass();
};
