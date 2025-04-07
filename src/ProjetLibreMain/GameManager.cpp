#include "pch.h"
#include "GameManager.h"
#include "AnimationData.h"
#include <optional>
#include "InputSystem.h"
#include "StateMachineSystem.h"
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

    if (!hellStageTexture.loadFromFile(AnimationData::getLevelSprite())) {
        std::cerr << "Erreur: Impossible de charger la texture du HellStage" << std::endl;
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
    SpComp.setPosition(100.f, 100.f);
    std::cout << "Position Slime: " << SpComp.getSprite().getPosition().x << ", " << SpComp.getSprite().getPosition().y << std::endl;
    std::cout << "Taille texture Slime: " << slimeTexture.getSize().x << "x" << slimeTexture.getSize().y << std::endl;

    std::cout << "Application de la texture du Black Wizard (Idle)..." << std::endl;
    SpComp2.setTexture(blackWizardTexture);
    SpComp2.setPosition(300.f, 100.f);
    std::cout << "Position Black Wizard Idle: " << SpComp2.getSprite().getPosition().x << ", " << SpComp2.getSprite().getPosition().y << std::endl;

    std::cout << "Application de la texture du Black Wizard (Walk)..." << std::endl;
    SpComp3.setTexture(blackWizardTexture);
    SpComp3.setPosition(500.f, 100.f);
    std::cout << "Position Black Wizard Walk: " << SpComp3.getSprite().getPosition().x << ", " << SpComp3.getSprite().getPosition().y << std::endl;

    std::cout << "Application de la texture du Black Wizard (Jump)..." << std::endl;
    SpComp4.setTexture(blackWizardTexture);
    SpComp4.setPosition(700.f, 100.f);
    std::cout << "Position Black Wizard Jump: " << SpComp4.getSprite().getPosition().x << ", " << SpComp4.getSprite().getPosition().y << std::endl;

    std::cout << "Application de la texture du Black Wizard (Attack)..." << std::endl;
    SpComp5.setTexture(blackWizardTexture);
    SpComp5.setPosition(900.f, 100.f);
    std::cout << "Position Black Wizard Attack: " << SpComp5.getSprite().getPosition().x << ", " << SpComp5.getSprite().getPosition().y << std::endl;

    std::cout << "Application de la texture du Hell Stage..." << std::endl;
    HellStage.setTexture(hellStageTexture);
    HellStage.setPosition(0.f, 0.f);
    std::cout << "Position Hell Stage: " << HellStage.getSprite().getPosition().x << ", " << HellStage.getSprite().getPosition().y << std::endl;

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
    auto timerSystem = gameManager->addSystem<TimerSystem>();
    auto animSystem = gameManager->addSystem<AnimationSystem>();
    auto collisionSystem = gameManager->addSystem<CollisionSystem>();
    auto inputSystem = gameManager->addSystem<InputSystem>();
    auto syncSystem = gameManager->addSystem<MovementSyncSystem>();
    auto stateMachineSystem = gameManager->addSystem<StateMachineSystem>();

    // Configurer le TimerSystem
    timerSystem->Reset();
    timerSystem->Start();

    // Configurer le StateMachineSystem
    if (stateMachineSystem) {
        stateMachineSystem->setTimer(timerSystem);
    }

    // Créer les entités
    Entity* player = CreatePlayer(gameManager);
    Entity* hellstage = CreatePlayer(gameManager);

    // Démarrer les systèmes
    timerSystem->start();
    animSystem->start();
    collisionSystem->start();
    inputSystem->start();
    syncSystem->start();
    if (stateMachineSystem) {
        stateMachineSystem->start();
    }
}

void GameManager::LoadAnimationFrame() {
    // Animation du Slime
    std::vector<sf::IntRect> slimeIdleFrames = AnimationData::getSlimeIdleFrames();
    if (!slimeIdleFrames.empty()) {
        auto slimeEntity = gameManager->createEntity("Slime");
        auto slimeAnim = gameManager->addComponent<AnimationComponent>(slimeEntity, slimeIdleFrames, 0.1f);
        if (slimeAnim) {
            SpComp.setAnimation(std::shared_ptr<AnimationComponent>(slimeAnim));
        }
    }

    // Animation du Black Wizard (Idle)
    std::vector<sf::IntRect> blackWizardIdleFrames = AnimationData::getBlackWizardIdleFrames();
    if (!blackWizardIdleFrames.empty()) {
        auto blackWizardIdleEntity = gameManager->createEntity("BlackWizardIdle");
        auto blackWizardIdleAnim = gameManager->addComponent<AnimationComponent>(blackWizardIdleEntity, blackWizardIdleFrames, 0.1f);
        if (blackWizardIdleAnim) {
            SpComp2.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardIdleAnim));
        }
    }

    // Animation du Black Wizard (Walk)
    std::vector<sf::IntRect> blackWizardWalkFrames = AnimationData::getBlackWizardWalkFrames();
    if (!blackWizardWalkFrames.empty()) {
        auto blackWizardWalkEntity = gameManager->createEntity("BlackWizardWalk");
        auto blackWizardWalkAnim = gameManager->addComponent<AnimationComponent>(blackWizardWalkEntity, blackWizardWalkFrames, 0.1f);
        if (blackWizardWalkAnim) {
            SpComp3.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardWalkAnim));
        }
    }

    // Animation du Black Wizard (Jump)
    std::vector<sf::IntRect> blackWizardJumpFrames = AnimationData::getBlackWizardJumpFrames();
    if (!blackWizardJumpFrames.empty()) {
        auto blackWizardJumpEntity = gameManager->createEntity("BlackWizardJump");
        auto blackWizardJumpAnim = gameManager->addComponent<AnimationComponent>(blackWizardJumpEntity, blackWizardJumpFrames, 0.1f);
        if (blackWizardJumpAnim) {
            SpComp4.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardJumpAnim));
        }
    }

    // Animation du Black Wizard (Attack)
    std::vector<sf::IntRect> blackWizardAttackFrames = AnimationData::getBlackWizardAttack1Frames();
    if (!blackWizardAttackFrames.empty()) {
        auto blackWizardAttackEntity = gameManager->createEntity("BlackWizardAttack");
        auto blackWizardAttackAnim = gameManager->addComponent<AnimationComponent>(blackWizardAttackEntity, blackWizardAttackFrames, 0.1f);
        if (blackWizardAttackAnim) {
            SpComp5.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardAttackAnim));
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

    int frameCount = 0;
    std::string lastState = "";
    
    sf::Clock clock;
    float deltaTime = 0.0f;

    // Démarrer le TimerSystem
    mTimer.Start();


    while (window.isOpen()) {
        // Calculer le deltaTime
        deltaTime = clock.restart().asSeconds();
        
        // Mettre à jour le TimerSystem avec le deltaTime
        mTimer.Tick();

        // Gestion des événements
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            
            // Transmettre l'événement au script du joueur
            if (player) {
                auto playerScript = gameManager->getScript<PlayerScript>(player);
                if (playerScript) {
                    playerScript->handleEvent(event.value());
                }
            }
        }

        // Debug - Afficher l'état actuel du joueur (mais uniquement toutes les 30 frames)
        frameCount++;
        if (player && frameCount % 30 == 0) {
            auto stateMachine = gameManager->getComponent<StateMachineComponent>(player);
            if (stateMachine) {
                std::string currentState = stateMachine->getCurrentStateName();
                if (!currentState.empty() && currentState != lastState) {
                    std::cout << "État actuel: " << currentState << std::endl;
                    lastState = currentState;
                }
            }
        }

        // Mise à jour avec le deltaTime correct
        std::cout << "DeltaTime: " << deltaTime << std::endl;
        OnUpdate(mTimer);
        Draw(mTimer);

        // Petite pause pour éviter une utilisation CPU excessive
        sf::sleep(sf::milliseconds(16)); // ~60 FPS
    }
}

void GameManager::OnUpdate(const TimerSystem& gt) {
    static int frameCount = 0;
    frameCount++;
    
    // Mise à jour du TimerSystem
    if (auto timerSystem = gameManager->getSystem<TimerSystem>()) {
        timerSystem->Tick();
    }

    // Mise à jour des animations
    SpComp.update(gt.DeltaTime());
    SpComp2.update(gt.DeltaTime());
    SpComp3.update(gt.DeltaTime());
    SpComp4.update(gt.DeltaTime());
    SpComp5.update(gt.DeltaTime());

    // Mise à jour du système ECS (qui inclut maintenant l'AnimationSystem)
    if (gameManager) {
        gameManager->update();
    }

    // Synchroniser la position du sprite avec le Transform pour le joueur
    if (player) {
        auto transform = gameManager->getComponent<Transform>(player);
        auto spriteComp = gameManager->getComponent<SpriteComponent>(player);
        
        if (transform && spriteComp) {
            spriteComp->setPosition(transform->getPosition().x, transform->getPosition().y);
        }
    }

    // Mise à jour des collisions
    sf::Vector2f pos = SpComp.getSprite().getPosition();
    mCollider->setPosition(pos.x, pos.y);

    if (mCollider->isCollidingWith(*mCollider2)) {
        Entity entityA("Player", 1);
        Entity entityB("Obstacle", 2);
        CollisionEvent collisionEvent(&entityA, &entityB);
    }
}

void GameManager::Draw(const TimerSystem& gt) {
    window.clear(sf::Color::Blue); 

    // Dessin des sprites
    window.draw(SpComp.getSprite());
    window.draw(SpComp2.getSprite());
    window.draw(SpComp3.getSprite());
    window.draw(SpComp4.getSprite());
    window.draw(SpComp5.getSprite());
    window.draw(HellStage.getSprite());

    // Dessin du joueur
    if (player) {
        auto playerSprite = gameManager->getComponent<SpriteComponent>(player);
        if (playerSprite) {
            window.draw(playerSprite->getSprite());
        }
    }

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
    player = ecsManager->createEntity("Player");

    // Position initiale du joueur - doit correspondre à la position Y dans l'état de saut
    float initialPosX = 600.0f;
    float initialPosY = 300.0f;

    // Ajouter le composant de transformation
    auto playerTransform = ecsManager->addComponent<Transform>(player);
    playerTransform->setPosition(initialPosX, initialPosY);

    // Ajouter le composant de sprite
    auto playerSprite = ecsManager->addComponent<SpriteComponent>(player);
    playerSprite->setTexture(blackWizardTexture);
    playerSprite->setPosition(initialPosX, initialPosY);

    // Ajouter le composant d'animation avec l'animation idle par défaut
    std::vector<sf::IntRect> idleFrames = AnimationData::getBlackWizardIdleFrames();
    auto playerAnimation = ecsManager->addComponent<AnimationComponent>(player, idleFrames, 0.1f);
    playerSprite->setAnimation(std::shared_ptr<AnimationComponent>(playerAnimation, [](AnimationComponent*) {}));

    // Ajouter les statistiques du joueur
    auto playerStats = ecsManager->addComponent<Life>(player, 100);

    // Ajouter le collider
    auto playerCollider = ecsManager->addComponent<ColliderComponent>(player);
    playerCollider->setCollisionMode(CollisionMode::AABB);

    // Ajouter le script du joueur qui gère la machine à états
    PlayerScript* ps = ecsManager->addScript<PlayerScript>(player);

    std::cout << "Player created successfully" << std::endl;
    return player;
}

Entity* GameManager::CreateHellStage(ECS_Manager* ecsManager)
{
    std::cout << "Creating HellStage..." << std::endl;
    hellstage = ecsManager->createEntity("HellStage");

    // Position initiale du joueur - doit correspondre à la position Y dans l'état de saut
    float initialPosX = 600.0f;
    float initialPosY = 300.0f;

    // Ajouter le composant de transformation
    auto hellstageTransform = ecsManager->addComponent<Transform>(hellstage);
    hellstageTransform->setPosition(initialPosX, initialPosY);

    // Ajouter le composant de sprite
    auto hellstageSprite = ecsManager->addComponent<SpriteComponent>(hellstage);
    hellstageSprite->setTexture(blackWizardTexture);
    hellstageSprite->setPosition(initialPosX, initialPosY);

    // Ajouter les statistiques du joueur
    auto hellstageStats = ecsManager->addComponent<Life>(hellstage, 100);

    // Ajouter le collider
    auto hellstageCollider = ecsManager->addComponent<ColliderComponent>(hellstage);
    hellstageCollider->setCollisionMode(CollisionMode::AABB);

    // Ajouter le script du joueur qui gère la machine à états
    HellStageScript* stageScript = ecsManager->addScript<HellStageScript>(hellstage);
    stageScript->start();

    std::cout << "HellStage created successfully" << std::endl;
    return hellstage;
}

