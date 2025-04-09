#pragma once
#include "Script.h"
#include <SFML/Graphics.hpp>

class PauseButtonScript : public Script
{
public:
    PauseButtonScript();
    void start() override;
    void update() override;
    void onClick();

private:
    bool isPaused;
    sf::RectangleShape buttonShape;
    sf::Text buttonText;
    sf::Font font;

    void togglePause();
    bool isMouseOverButton() const;
};
