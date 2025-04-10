#include "pch.h"
#include "GameManager.h"
#include "AnimationData.h"
#include <optional>
#include "InputSystem.h"
#include "StateMachineSystem.h"
#include <iostream>
#include <sstream>
#include <iomanip>

GameManager::GameManager()
    : mCollider(nullptr), mCollider2(nullptr), gameManager(new ECS_Manager()), interfaceSystem(nullptr)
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
    if (!backgroundTexrure.loadFromFile(AnimationData::getBackgroundSprite())) {
        std::cerr << "Erreur: Impossible de charger la texture du Background" << std::endl;
    }
    if (!projectileTexture.loadFromFile(AnimationData::getProjectileSprite())) {
        std::cerr << "Erreur: Impossible de charger la texture du Projectile" << std::endl;
    }
}

GameManager::~GameManager() {
    delete mCollider;
    delete mCollider2;
    delete gameManager;
    delete interfaceSystem;

    mCollider = nullptr;
    mCollider2 = nullptr;
    gameManager = nullptr;
    interfaceSystem = nullptr;
}

void GameManager::OnInit() {
    window.create(sf::VideoMode({ 1200, 720 }), "My window");
    mTimer.Reset();
    mTimer.Start();

    // Charger la police pour les textes
    if (!mFont.openFromFile("../../res/SfmlMotor/Arial.ttf")) {
        std::cerr << "Erreur: Impossible de charger la police" << std::endl;
    }

    // Initialiser le système d'interface
    interfaceSystem = new InterfaceSystem(mFont);
    interfaceSystem->init();
    interfaceSystem->setPlayerStatsTexture(blackWizardTexture);

    // Configurer l'animation du sprite du joueur pour la fenêtre de stats
    std::vector<sf::IntRect> idleFrames = AnimationData::getBlackWizardIdleFrames();
    if (!idleFrames.empty()) {
        interfaceSystem->setPlayerIdleFrames(idleFrames);
    }

    std::cout << "=== Chargement des textures ===" << std::endl;

    // Appliquer les textures aux sprites
    std::cout << "Application de la texture du Slime..." << std::endl;
    SpComp.setTexture(slimeTexture);
    SpComp.setPosition(100.f, 100.f);
    std::cout << "Position Slime: " << SpComp.getSprite().getPosition().x << ", "
        << SpComp.getSprite().getPosition().y << std::endl;
    std::cout << "Taille texture Slime: " << slimeTexture.getSize().x << "x"
        << slimeTexture.getSize().y << std::endl;

    std::cout << "Application de la texture du Hell Stage..." << std::endl;
    HellStage.setTexture(hellStageTexture, true);
    HellStage.setPosition(0.f, 0.f);
    std::cout << "Position Hell Stage: " << HellStage.getSprite().getPosition().x << ", "
        << HellStage.getSprite().getPosition().y << std::endl;

    std::cout << "Application de la texture du Background..." << std::endl;
    Background.setTexture(backgroundTexrure, true);
    Background.setPosition(0.f, 0.f);
    std::cout << "Position Background: " << Background.getSprite().getPosition().x << ", "
        << Background.getSprite().getPosition().y << std::endl;

    std::cout << "Application de la texture du Projectile..." << std::endl;
    Projectile.setTexture(projectileTexture, true);
	Projectile.setPosition(0.f, 200.f);
	std::cout << "Position Projectile: " << Projectile.getSprite().getPosition().x << ", "
		<< Projectile.getSprite().getPosition().y << std::endl;

    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u textureSize = backgroundTexrure.getSize();
    Background.setScale(
        static_cast<float>(windowSize.x) / textureSize.x,
        static_cast<float>(windowSize.y) / textureSize.y
    );

    // Charger les animations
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

    // Créer les entités principales
    Entity* player = CreatePlayer(gameManager);
    Entity* hellstage = CreateHellStage(gameManager);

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
}

void GameManager::OnRender() {
    Draw(mTimer);
}

void GameManager::Run() {
    OnInit();

    // Les textures et positions sont déjà configurées dans OnInit()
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
        mTimer.Tick();

        // Gestion des événements
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            // Propagation de l'événement au script du joueur
            if (player) {
                auto playerScript = gameManager->getScript<PlayerScript>(player);
                if (playerScript) {
                    playerScript->handleEvent(event.value());
                }
            }
        }

        // Mise à jour et dessin
        OnUpdate(mTimer);
        Draw(mTimer);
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

    // Mise à jour des animations du Slime
    SpComp.update(gt.DeltaTime());

    // Mise à jour du système ECS (AnimationSystem, etc.)
    if (gameManager) {
        gameManager->update();
    }

    // Synchroniser la position du Sprite du joueur avec son Transform
    if (player) {
        auto transform = gameManager->getComponent<Transform>(player);
        auto spriteComp = gameManager->getComponent<SpriteComponent>(player);
        if (transform && spriteComp) {
            spriteComp->setPosition(transform->getPosition().x, transform->getPosition().y);
        }

        // Exemple d'interaction : augmentation d'expérience avec la touche L
        static bool lKeyPressed = false;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L)) {
            if (!lKeyPressed) {
                lKeyPressed = true;
                auto playerScript = gameManager->getScript<PlayerScript>(player);
                if (playerScript) {
                    playerScript->gainExperience(50);
                    std::cout << "Niveau: " << playerScript->getLevel() << std::endl;
                }
            }
        }
        else {
            lKeyPressed = false;
        }

        // Soins (H) et dégâts (J)
        static bool hKeyPressed = false;
        static bool jKeyPressed = false;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::H)) {
            if (!hKeyPressed) {
                hKeyPressed = true;
                auto lifeComponent = gameManager->getComponent<Life>(player);
                if (lifeComponent) {
                    lifeComponent->heal(20);
                    std::cout << "Soin appliqué, HP: " << lifeComponent->getCurrentHealth() << std::endl;
                }
            }
        }
        else {
            hKeyPressed = false;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::J)) {
            if (!jKeyPressed) {
                jKeyPressed = true;
                auto lifeComponent = gameManager->getComponent<Life>(player);
                if (lifeComponent) {
                    lifeComponent->takeDamage(15);
                    std::cout << "Dégâts infligés, HP: " << lifeComponent->getCurrentHealth() << std::endl;
                }
            }
        }
        else {
            jKeyPressed = false;
        }

        // Mise à jour de l'interface
        auto lifeComponent = gameManager->getComponent<Life>(player);
        if (lifeComponent) {
            interfaceSystem->update(lifeComponent, gt.DeltaTime());
        }
    }

    // Mise à jour de l'entité HellStage
    if (hellstage) {
        auto hellStageTransform = gameManager->getComponent<Transform>(hellstage);
        auto hellStageSprite = gameManager->getComponent<SpriteComponent>(hellstage);
        if (hellStageTransform && hellStageSprite) {
            hellStageSprite->setPosition(hellStageTransform->getPosition().x, hellStageTransform->getPosition().y);
        }
    }

    // Exemple de mise à jour des collisions (pour debug)
    sf::Vector2f pos = SpComp.getSprite().getPosition();
    mCollider->setPosition(pos.x, pos.y);
    if (mCollider->isCollidingWith(*mCollider2)) {
        Entity entityA("Player", 1);
        Entity entityB("Obstacle", 2);
        CollisionEvent collisionEvent(&entityA, &entityB);
    }

    // Toggle de la fenêtre de statistiques avec la touche P
    static bool pKeyPressed = false;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P)) {
        if (!pKeyPressed) {
            pKeyPressed = true;
            interfaceSystem->toggleStatsWindow();
        }
    }
    else {
        pKeyPressed = false;
    }

    static bool eKeyPressed = false;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E)) {
        if (!eKeyPressed) {
            eKeyPressed = true;

            Entity* projectileEntity = gameManager->createEntity("Projectile");

            auto projectileTransform = gameManager->addComponent<Transform>(projectileEntity);
            if (player) {
                auto playerTransform = gameManager->getComponent<Transform>(player);
                auto playerSprite = gameManager->getComponent<SpriteComponent>(player);
                if (playerTransform && playerSprite) {
                    sf::Vector2f playerPos = playerTransform->getPosition();

                    sf::FloatRect playerBounds = playerSprite->getSprite().getLocalBounds();
                    
                    bool facingLeft = (playerSprite->getSprite().getScale().x < 0.f);

                    sf::Vector2f projPos;
                    projPos.x = playerPos.x + playerBounds.position.x;
                    projPos.x = facingLeft ? playerPos.x - playerBounds.position.x : playerPos.x + playerBounds.position.y;
                    projPos.y = playerPos.y + (playerBounds.position.y / 2.f) - (static_cast<float>(projectileTexture.getSize().y) / 2.f) +1700;
                    projectileTransform->setPosition(projPos);
                    std::cout << "Projectile créé à : (" << projPos.x << ", " << projPos.y << ")" << std::endl;
                }
            }

            auto projectileScript = gameManager->addScript<BasicProjectileScript>(projectileEntity);
            projectileScript->setEntity(projectileEntity);
            auto playerSprite = gameManager->getComponent<SpriteComponent>(player);
            if (playerSprite) {
                bool facingLeft = (playerSprite->getSprite().getScale().x < 0.f);
                sf::Vector2f projVelocity = facingLeft ? sf::Vector2f(-200.f, 0.f) : sf::Vector2f(200.f, 0.f);
                projectileScript->setVelocity(projVelocity);
            }
            projectileScript->start();

            auto projectileSprite = gameManager->addComponent<SpriteComponent>(projectileEntity);
            projectileSprite->setTexture(projectileTexture, true);
            projectileSprite->setScale(0.01f, 0.01f);
            projectileSprite->setPosition(projectileTransform->getPosition().x, projectileTransform->getPosition().y);
            std::cout << "SpriteComponent ajouté pour le projectile." << std::endl;
        }
    }
    else {
        eKeyPressed = false;
    }


    // --- Synchronisation du SpriteComponent pour tous les projectiles ---
const std::vector<Entity*>& allEntities = gameManager->getAllEntities();
for (Entity* entity : allEntities) {
    if (entity->getName() == "Projectile") {
        auto projTransform = gameManager->getComponent<Transform>(entity);
        auto projSprite = gameManager->getComponent<SpriteComponent>(entity);
        if (projTransform && projSprite) {
            projSprite->setPosition(projTransform->getPosition().x, projTransform->getPosition().y);
        }
    }
}

}



void GameManager::Draw(const TimerSystem& gt) {
    window.clear(sf::Color::Black);
    window.draw(Background.getSprite());

    if (hellstage) {
        auto hellStageSprite = gameManager->getComponent<SpriteComponent>(hellstage);
        if (hellStageSprite) {
            window.draw(hellStageSprite->getSprite());
        }
    }

    if (player) {
        auto playerCollider = gameManager->getComponent<ColliderComponent>(player);
        if (playerCollider) {
            const sf::FloatRect& playerBounds = playerCollider->getBoundingBox();
            sf::RectangleShape playerHitbox;
            playerHitbox.setPosition(sf::Vector2f(playerBounds.position.x, playerBounds.position.y));
            playerHitbox.setSize(sf::Vector2f(playerBounds.size.x, playerBounds.size.y));
            playerHitbox.setFillColor(sf::Color::Transparent);
            playerHitbox.setOutlineColor(sf::Color::Red);
            playerHitbox.setOutlineThickness(1.f);
            window.draw(playerHitbox);
        }
    }

    // Dessin des sprites généraux (exemple : Slime)
    window.draw(SpComp.getSprite());

    // Dessin du joueur
    if (player) {
        auto playerSprite = gameManager->getComponent<SpriteComponent>(player);
        auto playerCollider = gameManager->getComponent<ColliderComponent>(player);
        if (playerSprite) {
            playerCollider->updateFromSprite(playerSprite->getSprite());
            window.draw(playerSprite->getSprite());
        }
    }

    // Dessin des colliders (pour debug)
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

    // --- Dessin des projectiles ---
// Itérer sur toutes les entités et afficher celles dont le nom est "Projectile"
    const std::vector<Entity*>& allEntities = gameManager->getAllEntities();
    for (Entity* entity : allEntities) {
        if (entity->getName() == "Projectile") {
            auto projTransform = gameManager->getComponent<Transform>(entity);
            auto projSprite = gameManager->getComponent<SpriteComponent>(entity);
            if (projTransform && projSprite) {
                projSprite->setPosition(projTransform->getPosition().x, projTransform->getPosition().y);

                std::cout << std::fixed << std::setprecision(2)
                    << "[Projectile Debug] Position: ("
                    << projTransform->getPosition().x << ", "
                    << projTransform->getPosition().y << ")\n";
                // Ajout de cette ligne pour dessiner le sprite du projectile
                window.draw(projSprite->getSprite());
            }
        }
    }



    // Dessiner l'interface
    interfaceSystem->draw(window);
    window.display();
}



Entity* GameManager::CreatePlayer(ECS_Manager* ecsManager)
{
    std::cout << "Creating Player..." << std::endl;
    player = ecsManager->createEntity("Player");

    float initialPosX = 600.0f;
    float initialPosY = 455.0f;

    auto playerTransform = ecsManager->addComponent<Transform>(player);
    playerTransform->setPosition(initialPosX, initialPosY);

    auto playerSprite = ecsManager->addComponent<SpriteComponent>(player);
    playerSprite->setTexture(blackWizardTexture);
    playerSprite->setPosition(initialPosX, initialPosY);

    std::vector<sf::IntRect> idleFrames = AnimationData::getBlackWizardIdleFrames();
    auto playerAnimation = ecsManager->addComponent<AnimationComponent>(player, idleFrames, 0.1f);
    playerSprite->setAnimation(std::shared_ptr<AnimationComponent>(playerAnimation, [](AnimationComponent*) {}));

    auto playerStats = ecsManager->addComponent<Life>(player, 100);
    std::cout << "Statistiques initiales du joueur:" << std::endl;
    std::cout << "Niveau: " << playerStats->getLevel() << std::endl;
    std::cout << "Expérience: " << playerStats->getExperience() << "/" << playerStats->getExperienceToNextLevel() << std::endl;
    std::cout << "Santé: " << playerStats->getCurrentHealth() << "/" << playerStats->getMaxHealth() << std::endl;
    std::cout << "Attaque: " << playerStats->getAttack() << std::endl;
    std::cout << "Défense: " << playerStats->getDefense() << std::endl;

    auto playerCollider = ecsManager->addComponent<ColliderComponent>(player);

    PlayerScript* ps = ecsManager->addScript<PlayerScript>(player);
    std::cout << "Player created successfully" << std::endl;
    return player;
}

Entity* GameManager::CreateHellStage(ECS_Manager* ecsManager)
{
    std::cout << "Creating HellStage..." << std::endl;
    hellstage = ecsManager->createEntity("HellStage");

    float initialPosX = 100.0f;
    float initialPosY = -300.0f;

    auto hellstageTransform = ecsManager->addComponent<Transform>(hellstage);
    hellstageTransform->setPosition(initialPosX, initialPosY);

    auto hellstageSprite = ecsManager->addComponent<SpriteComponent>(hellstage);
    hellstageSprite->setTexture(hellStageTexture, true);
    hellstageSprite->setPosition(initialPosX, initialPosY);

    sf::Vector2u textureSize = hellStageTexture.getSize();

    auto hellstageCollider = ecsManager->addComponent<ColliderComponent>(hellstage);
    hellstageCollider->setCollisionMode(CollisionMode::AABB);
    hellstageCollider->updateFromSprite(hellstageSprite->getSprite());

    std::vector<sf::Color> allowedColors = { sf::Color::Blue };

    HellStageScript* stageScript = ecsManager->addScript<HellStageScript>(hellstage);
    stageScript->start();

    std::cout << "HellStage created successfully" << std::endl;
    return hellstage;
}
