#include "pch.h"
#include "GameManager.h"
#include "AnimationData.h"
#include <optional>
#include"InputSystem.h"
#include <iostream>


GameManager::GameManager()
    : mCollider(nullptr), mCollider2(nullptr), gameManager(new ECS_Manager())
{
    // Charger les textures
    if (!slimeTexture.loadFromFile(AnimationData::getSlimeSpritePath())) {
        std::cerr << "Erreur: Impossible de charger la texture du Slime" << std::endl;
    }
    if (!blackWizardTexture.loadFromFile(AnimationData::getBlackWizardSpritePath())) {
        std::cerr << "Erreur: Impossible de charger la texture du Black Wizard" << std::endl;
    }
}

GameManager::~GameManager() {
    delete mCollider;
    delete mCollider2;
    delete gameManager;
    
    mCollider = nullptr;
    mCollider2 = nullptr;
    gameManager = nullptr;
}

void GameManager::OnInit() {
    window.create(sf::VideoMode({ 1200, 720 }), "My window");
    mTimer.Reset();
    mTimer.Start();

    std::cout << "=== Chargement des textures ===" << std::endl;
    
    // Appliquer les textures aux sprites
    std::cout << "Application de la texture du Slime..." << std::endl;
    SpComp.setTexture(slimeTexture);
    SpComp.setPosition(600.f, 200.f);

    std::cout << "Application de la texture du Black Wizard (Idle)..." << std::endl;
    SpComp2.setTexture(blackWizardTexture);
    SpComp2.setPosition(200.f, 200.f);

    std::cout << "Application de la texture du Black Wizard (Walk)..." << std::endl;
    SpComp3.setTexture(blackWizardTexture);
    SpComp3.setPosition(200.f, 300.f);

    std::cout << "Application de la texture du Black Wizard (Jump)..." << std::endl;
    SpComp4.setTexture(blackWizardTexture);
    SpComp4.setPosition(200.f, 400.f);

    std::cout << "Application de la texture du Black Wizard (Attack)..." << std::endl;
    SpComp5.setTexture(blackWizardTexture);
    SpComp5.setPosition(200.f, 500.f);

    // Puis charger les animations
    std::cout << "\n=== Configuration des animations ===" << std::endl;
    LoadAnimationFrame();
    
    // Initialiser l'ECS
    std::cout << "\n=== Initialisation de l'ECS ===" << std::endl;
    SetupECS();
}

void GameManager::SetupECS()
{
    // Créer les systèmes
    auto collisionSystem = gameManager->addSystem<CollisionSystem>();
    auto inputSystem = gameManager->addSystem<InputSystem>();
    auto syncSystem = gameManager->addSystem<MovementSyncSystem>();

    // Créer les entités
    Entity* player = CreatePlayer(gameManager);

    // Démarrer les systèmes
    collisionSystem->start();
    inputSystem->start();
    syncSystem->start();
}

void GameManager::LoadAnimationFrame() {
    // Animation du Slime
    std::vector<sf::IntRect> slimeIdleFrames = AnimationData::getSlimeIdleFrames();
    if (!slimeIdleFrames.empty()) {
        auto slimeEntity = gameManager->createEntity("Slime");
        auto slimeAnim = gameManager->addComponent<AnimationComponent>(slimeEntity, slimeIdleFrames, 0.1f);
        if (slimeAnim) {
            SpComp.setAnimation(std::shared_ptr<AnimationComponent>(slimeAnim, [](AnimationComponent*) {}));
        }
    }

    // Animation du Black Wizard (Idle)
    std::vector<sf::IntRect> blackWizardIdleFrames = AnimationData::getBlackWizardIdleFrames();
    if (!blackWizardIdleFrames.empty()) {
        auto blackWizardIdleEntity = gameManager->createEntity("BlackWizardIdle");
        auto blackWizardIdleAnim = gameManager->addComponent<AnimationComponent>(blackWizardIdleEntity, blackWizardIdleFrames, 0.1f);
        if (blackWizardIdleAnim) {
            SpComp2.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardIdleAnim, [](AnimationComponent*) {}));
        }
    }

    // Animation du Black Wizard (Walk)
    std::vector<sf::IntRect> blackWizardWalkFrames = AnimationData::getBlackWizardWalkFrames();
    if (!blackWizardWalkFrames.empty()) {
        auto blackWizardWalkEntity = gameManager->createEntity("BlackWizardWalk");
        auto blackWizardWalkAnim = gameManager->addComponent<AnimationComponent>(blackWizardWalkEntity, blackWizardWalkFrames, 0.1f);
        if (blackWizardWalkAnim) {
            SpComp3.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardWalkAnim, [](AnimationComponent*) {}));
        }
    }

    // Animation du Black Wizard (Jump)
    std::vector<sf::IntRect> blackWizardJumpFrames = AnimationData::getBlackWizardJumpFrames();
    if (!blackWizardJumpFrames.empty()) {
        auto blackWizardJumpEntity = gameManager->createEntity("BlackWizardJump");
        auto blackWizardJumpAnim = gameManager->addComponent<AnimationComponent>(blackWizardJumpEntity, blackWizardJumpFrames, 0.1f);
        if (blackWizardJumpAnim) {
            SpComp4.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardJumpAnim, [](AnimationComponent*) {}));
        }
    }

    // Animation du Black Wizard (Attack)
    std::vector<sf::IntRect> blackWizardAttackFrames = AnimationData::getBlackWizardAttack1Frames();
    if (!blackWizardAttackFrames.empty()) {
        auto blackWizardAttackEntity = gameManager->createEntity("BlackWizardAttack");
        auto blackWizardAttackAnim = gameManager->addComponent<AnimationComponent>(blackWizardAttackEntity, blackWizardAttackFrames, 0.1f);
        if (blackWizardAttackAnim) {
            SpComp5.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardAttackAnim, [](AnimationComponent*) {}));
        }
    }
}

void GameManager::OnRender() {
    Draw(mTimer);
}

void GameManager::Run() {
    OnInit();

    // Les textures sont déjà chargées dans le constructeur
    // Les positions sont déjà définies dans OnInit()

    sf::FloatRect bounds = SpComp.getSprite().getGlobalBounds();
    mCollider = new ColliderComponent(bounds.position.x, bounds.position.y, bounds.size.x, bounds.size.y);
    mCollider2 = new ColliderComponent(400.f, 200.f, bounds.size.x, bounds.size.y);

    while (window.isOpen()) {
        mTimer.Tick();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        OnUpdate(mTimer);
        Draw(mTimer);
    }
}

void GameManager::OnUpdate(const TimerSystem& gt) {
    static int frameCount = 0;
    frameCount++;
    
    // Mise à jour des animations
    SpComp.update(gt.DeltaTime());
    SpComp2.update(gt.DeltaTime());
    SpComp3.update(gt.DeltaTime());
    SpComp4.update(gt.DeltaTime());
    SpComp5.update(gt.DeltaTime());

    // Mise à jour du système ECS
    if (gameManager) {
        gameManager->update();
    }

    // Mise à jour des collisions
    sf::Vector2f pos = SpComp.getSprite().getPosition();
    mCollider->setPosition(pos.x, pos.y);

    if (mCollider->isCollidingWith(*mCollider2))
    {
        Entity entityA("Player", 1);
        Entity entityB("Obstacle", 2);
        CollisionEvent collisionEvent(&entityA, &entityB);

    }
}

void GameManager::Draw(const TimerSystem& gt) {
    window.clear(sf::Color::Blue);

    // Dessin des sprites sans mise à jour
    window.draw(SpComp.getSprite());
    window.draw(SpComp2.getSprite());
    window.draw(SpComp3.getSprite());
    window.draw(SpComp4.getSprite());
    window.draw(SpComp5.getSprite());

    // Dessin des colliders
    sf::RectangleShape rect;
    const sf::FloatRect& bounds = mCollider->getBoundingBox();
    rect.setPosition(sf::Vector2f(bounds.position.x, bounds.position.y));
    rect.setSize(sf::Vector2f(bounds.size.x, bounds.size.y));
    rect.setFillColor(sf::Color::Transparent);
    rect.setOutlineColor(sf::Color::Red);
    rect.setOutlineThickness(1.f);
    window.draw(rect);

    sf::RectangleShape rect2;
    const sf::FloatRect& bounds2 = mCollider2->getBoundingBox();
    rect2.setPosition(sf::Vector2f(bounds2.position.x, bounds2.position.y));
    rect2.setSize(sf::Vector2f(bounds2.size.x, bounds2.size.y));
    rect2.setFillColor(sf::Color::Transparent);
    rect2.setOutlineColor(sf::Color::Green);
    rect2.setOutlineThickness(1.f);
    window.draw(rect2);

    window.display();
}

Entity* GameManager::CreatePlayer(ECS_Manager* ecsManager)
{
    std::cout << "Creating Player..." << std::endl;
    Entity* player = ecsManager->createEntity("Player");

    auto playerTransform = ecsManager->addComponent<Transform>(player);
    //playerTransform->setSize(1.0f, 1.0f, 1.0f);
    playerTransform->setPosition(0.0f, 0.0f);

    auto playerStats = ecsManager->addComponent<Life>(player, 100); // Valeur initiale de vie à 100
    //playerStats->setMoveSpeed(2.0f);

    auto playerCollider = ecsManager->addComponent<ColliderComponent>(player);
    //playerCollider->SetRadius(1.0f);
    //playerCollider->SetActive(true);

    PlayerScript* ps = ecsManager->addScript<PlayerScript>(player);

    std::cout << "Player created successfully" << std::endl;
    return player;
}

