#pragma once
#include "TimerSystem.h"
#include "CollisionSystem.h"
#include "CollisionEvent.h"
#include "MovementSyncSystem.h"
#include "../SfmlMotor/AnimationSystem.h"
#include "HellStageScript.h"
#include "InterfaceSystem.h"

#include "SpriteComponent.h"
#include "ColliderComponent.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include"ECS_Manager.h"
#include "Stats.h"
#include"Transform.h"
#include "PlayerScript.h"
#include "BasicProjectileScript.h"

class GameManager
{
public:
    GameManager();
    ~GameManager();

    void Run();

private:
    void LoadAnimationFrame();
    void OnInit();
    void SetupECS();
    void OnUpdate(const TimerSystem& gt);
    void OnRender();
    void Draw(const TimerSystem& gt);

    TimerSystem mTimer;
    SpriteComponent SpComp;
    SpriteComponent HellStage;
    SpriteComponent Background;
    SpriteComponent Projectile;

    Entity* player;
    Entity* hellstage;

    sf::Texture slimeTexture;
    sf::Texture blackWizardTexture;
    sf::Texture hellStageTexture;
    sf::Texture backgroundTexrure;
    sf::Texture projectileTexture;

    ColliderComponent* mCollider;
    ColliderComponent* mCollider2;

    ECS_Manager* gameManager;

    Entity* CreatePlayer(ECS_Manager* ecsManager);
    Entity* CreateHellStage(ECS_Manager* ecsManager);

    sf::RenderWindow window;
    sf::Font mFont;
    InterfaceSystem* interfaceSystem;
};