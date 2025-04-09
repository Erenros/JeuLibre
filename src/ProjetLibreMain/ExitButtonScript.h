#pragma once
#include <string>

enum class GameState
{
    MainMenu,
    CharacterSelectionMenu,
    GameScene,
    PauseMenu
};

extern GameState currentGameState; // Tracks the current state of the game
extern std::string selectedClass;  // Tracks the currently selected class