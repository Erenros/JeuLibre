#pragma once
#include "TimerSystem.h"
#include "CollisionSystem.h"
#include "CollisionEvent.h"
#include "MovementSyncSystem.h"

#include "SpriteComponent.h"
#include "ColliderComponent.h"
#include "Stats.h"
#include "Transform.h"

#include "PlayerScript.h"
#include "HellStageScript.h"

#include "ECS_Manager.h"
#include "StageSystem.h"
#include <iostream>
#include <SFML/Graphics.hpp>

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

    ECS_Manager* gameManager;
    StageSystem* stageSystem;

    Entity* CreatePlayer(ECS_Manager* ecsManager);
    Entity* CreateHellStage(ECS_Manager* ecsManager);

    sf::RenderWindow window;
    sf::Font mFont;
};
