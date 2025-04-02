#pragma once
#include "TimerSystem.h"
#include "SpriteComponent.h"
#include "ColliderComponent.h"
#include "CollisionEvent.h"
#include <SFML/Graphics.hpp>
#include <iostream>

class GameManager
{
public:
    GameManager();
    ~GameManager();

    void Run();

private:
    void LoadAnimationFrame();
    void OnInit();
    void SetupECS(GameManager* game);
    void OnUpdate(const TimerSystem& gt);
    void OnRender();
    void Draw(const TimerSystem& gt);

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