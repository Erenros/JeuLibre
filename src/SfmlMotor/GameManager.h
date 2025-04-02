#pragma once
#include "TimerSystem.h"
#include "SpriteComponent.h"
#include "ColliderComponent.h"
#include "CollisionEvent.h"

class GameManager
{


private:

	// __ Game loop __ 
	//void UpdatePhysics();
	virtual void Update(const TimerSystem& gt);
	virtual void Draw(const TimerSystem& gt);

public:
	GameManager();
	void Run();

	// __ Window __ 
	//void CreateWindow(const char* title, int fpsLimit = 60);
	//sf::VideoMode GetVideoMode();
	//void CreateWindow(unsigned int width, unsigned int height, const char* title, int fpsLimit = 60);

protected:
	TimerSystem mTimer;
	SpriteComponent SpComp;
	SpriteComponent SpComp2;	
	SpriteComponent SpComp3;
	SpriteComponent SpComp4;
	SpriteComponent SpComp5;

	ColliderComponent* mCollider;
	ColliderComponent* mCollider2;

	sf::RenderWindow window;
	sf::Font mFont;
};

