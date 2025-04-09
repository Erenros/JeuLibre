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
#include "CollisionEvent.h"
#include "CollisionSystem.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include"ECS_Manager.h"
#include "Stats.h"
#include"Transform.h"
#include "PlayerScript.h"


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
    void DrawStatsWindow();
    void ToggleStatsWindow();

    TimerSystem mTimer;
    SpriteComponent SpComp;
 
    SpriteComponent HellStage;
    SpriteComponent Background;

    Entity* player;
    Entity* hellstage;

    sf::Texture slimeTexture;
    sf::Texture blackWizardTexture;
    sf::Texture hellStageTexture;
    sf::Texture backgroundTexrure;

    ColliderComponent* mCollider;
    ColliderComponent* mCollider2;


    ECS_Manager* gameManager;

    Entity* CreatePlayer(ECS_Manager* ecsManager);
    Entity* CreateHellStage(ECS_Manager* ecsManager);

    sf::RenderWindow window;
    sf::Font mFont;
    
    // Variables pour la fenêtre de statistiques
    bool showStatsWindow;
    sf::RectangleShape statsBackground;
    sf::RectangleShape expBarBackground;
    sf::RectangleShape expBarFill;
    sf::Text* statsText;
    sf::Text* levelText;
    sf::Text* expText;
    sf::Text* healthText;
    sf::Text* attackText;
    sf::Text* defenseText;
    sf::Sprite* playerStatsSprite;
    sf::Texture playerStatsTexture;

    // Variables pour l'indicateur de vie circulaire
    sf::CircleShape healthCircle;
    sf::CircleShape healthCircleBackground;
    float healthCircleRadius;
    sf::Vector2f healthCirclePosition;

    InterfaceSystem* interfaceSystem;
};