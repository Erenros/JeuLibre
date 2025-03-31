#pragma once
#include "GameTimer.h"
#include "SpriteComponent.h"


class GameManager
{


private:

	// __ Game loop __ 
	//void UpdatePhysics();
	virtual void Update(const GameTimer& gt);
	virtual void Draw(const GameTimer& gt);

public:
	GameManager();
	void Run();

	// __ Window __ 
	//void CreateWindow(const char* title, int fpsLimit = 60);
	//sf::VideoMode GetVideoMode();
	//void CreateWindow(unsigned int width, unsigned int height, const char* title, int fpsLimit = 60);

protected:
	GameTimer mTimer;
	SpriteComponent SpComp;

	sf::RenderWindow window;
	sf::Font mFont;
};

