#include "pch.h"
#include "GameManager.h"
#include "AnimationData.h"
#include <optional>

static SpriteComponent* mPlayerSprite = nullptr;

GameManager::GameManager()
    : mCollider(nullptr)
    , mCollider2(nullptr)
    , gameManager(nullptr)
{
    gameManager = new ECS_Manager();
}

GameManager::~GameManager() {
    delete mCollider;
    delete mCollider2;
    delete gameManager;
}

void GameManager::OnInit() {
    window.create(sf::VideoMode({ 1200, 720 }), "My window");
    mTimer.Reset();
}

void GameManager::SetupECS(GameManager* game)
{
    auto collisionSystem = gameManager->addSystem<CollisionSystem>();
    Entity* player = CreatePlayer(gameManager);
    collisionSystem->start();
}

void GameManager::LoadAnimationFrame() {
    // Slime Idle Animation pour SpComp
    {
        std::vector<sf::IntRect> frames = AnimationData::getSlimeIdleFrames();
        AnimationComponent* anim = new AnimationComponent(frames, 0.2f);
        SpComp.setAnimation(anim);
    }

    // Black Wizard Idle Animation pour SpComp2
    {
        std::vector<sf::IntRect> frames = AnimationData::getBlackWizardIdleFrames();
        AnimationComponent* anim = new AnimationComponent(frames, 0.2f);
        SpComp2.setAnimation(anim);
    }

    // Black Wizard Walk Animation pour SpComp3
    {
        std::vector<sf::IntRect> frames = AnimationData::getBlackWizardWalkFrames();
        AnimationComponent* anim = new AnimationComponent(frames, 0.2f);
        SpComp3.setAnimation(anim);
    }

    // Black Wizard Jump Animation pour SpComp4
    {
        std::vector<sf::IntRect> frames = AnimationData::getBlackWizardJumpFrames();
        AnimationComponent* anim = new AnimationComponent(frames, 0.2f);
        SpComp4.setAnimation(anim);
    }

    // Black Wizard Attack 1 Animation pour SpComp5
    {
        std::vector<sf::IntRect> frames = AnimationData::getBlackWizardAttack1Frames();
        AnimationComponent* anim = new AnimationComponent(frames, 0.2f);
        SpComp5.setAnimation(anim);
    }
}
void GameManager::OnRender() {
    Draw(mTimer);
}

void GameManager::Run() {
    OnInit();

    // D'abord, définir les textures et positions
    SpComp.setTexture(AnimationData::getSlimeSpritePath());
    SpComp.setPosition(600, 200);

    SpComp2.setTexture(AnimationData::getBlackWizardSpritePath());
    SpComp2.setPosition(200, 200);

    SpComp3.setTexture(AnimationData::getBlackWizardSpritePath());
    SpComp3.setPosition(200, 300);

    SpComp4.setTexture(AnimationData::getBlackWizardSpritePath());
    SpComp4.setPosition(200, 400);

    SpComp5.setTexture(AnimationData::getBlackWizardSpritePath());
    SpComp5.setPosition(200, 500);

    // Ensuite, affecter les animations une fois que les textures sont définies
    LoadAnimationFrame();

    // Création des colliders à partir d'un sprite de test (SpComp)
    sf::FloatRect bounds = SpComp.getSprite().getGlobalBounds();
    mCollider = new ColliderComponent(bounds.position.x, bounds.position.y, bounds.size.x, bounds.size.y);
    mCollider2 = new ColliderComponent(400.f, 200.f, bounds.size.x, bounds.size.y);

    // Configuration de l'ECS (création d'entités et systèmes)
    SetupECS(this);

    while (window.isOpen())
    {

        mTimer.Tick();


        while (const std::optional event = window.pollEvent())
        {

            if (event->is<sf::Event::Closed>())
                window.close();
        }

        OnUpdate(mTimer);
        Draw(mTimer);
    }
}

void GameManager::OnUpdate(const TimerSystem& gt) {
    SpComp.update(gt.DeltaTime());
    SpComp2.update(gt.DeltaTime());
    SpComp3.update(gt.DeltaTime());
    SpComp4.update(gt.DeltaTime());
    SpComp5.update(gt.DeltaTime());

    if (mPlayerSprite)
        mPlayerSprite->update(gt.DeltaTime());

    sf::Vector2f pos = SpComp.getSprite().getPosition();
    mCollider->setPosition(pos.x, pos.y);

    if (mCollider->isCollidingWith(*mCollider2))
    {
        Entity entityA("Player", 1);
        Entity entityB("Obstacle", 2);
        CollisionEvent collisionEvent(&entityA, &entityB);
        std::cout << "Collision détectée et événement déclenché !" << std::endl;
    }
}

void GameManager::Draw(const TimerSystem& gt) {
    window.clear(sf::Color::Blue);

    SpComp.update(gt.DeltaTime());
    window.draw(SpComp.getSprite());

    SpComp2.update(gt.DeltaTime());
    window.draw(SpComp2.getSprite());

    SpComp3.update(gt.DeltaTime());
    window.draw(SpComp3.getSprite());

    SpComp4.update(gt.DeltaTime());
    window.draw(SpComp4.getSprite());

    SpComp5.update(gt.DeltaTime());
    window.draw(SpComp5.getSprite());

    if (mPlayerSprite)
        window.draw(mPlayerSprite->getSprite());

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
    playerTransform->setPosition(0.0f, 0.0f);

    auto playerRigidBody = ecsManager->addComponent<RigidBody>(player);
    playerRigidBody->setPosition({ 0.0f, 0.0f });

    auto playerStats = ecsManager->addComponent<Stats>(player);
    auto playerCollider = ecsManager->addComponent<ColliderComponent>(player);

    InputSystem* inputSystem = ecsManager->getSystem<InputSystem>();
    PlayerScript* ps = ecsManager->addScript<PlayerScript>(player);
    ps->setRigidBody(playerRigidBody);
    ps->setInputSystem(inputSystem);

    SpriteComponent* spriteComp = ecsManager->addComponent<SpriteComponent>(player);
    spriteComp->setTexture("../../res/ProjetLibreMain/BlackWizardSpriteSheet.png");
    spriteComp->setPosition(0, 0);

    {
        std::vector<sf::IntRect> walkFrames = AnimationData::getBlackWizardWalkFrames();
        AnimationComponent* walkAnimation = new AnimationComponent(walkFrames, 0.2f);
        spriteComp->setAnimation(walkAnimation);
    }

    mPlayerSprite = spriteComp;

    std::cout << "Player created successfully" << std::endl;
    return player;
}
