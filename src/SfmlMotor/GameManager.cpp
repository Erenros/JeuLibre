#include "pch.h"
#include "GameManager.h"

GameManager::GameManager()
    : mCollider(nullptr), mCollider2(nullptr)
{

}

GameManager::~GameManager() {
    delete mCollider;
    delete mCollider2;
}

void GameManager::OnInit() {
    window.create(sf::VideoMode({ 1200, 720 }), "My window");
    mTimer.Reset();
    LoadAnimationFrame();
}

void GameManager::SetupECS(GameManager* game)
{
}

void GameManager::LoadAnimationFrame() {
    // Définition des cadres de l'animation d'inactivité (idle)
    std::vector<sf::IntRect> slimeIdleFrames = {
        sf::IntRect({278, 80}, {65, 46}),
        sf::IntRect({398, 80}, {65, 46}),
        sf::IntRect({514, 80}, {65, 46}),
        sf::IntRect({629, 80}, {65, 46}),
        sf::IntRect({746, 80}, {65, 46}),
        sf::IntRect({859, 80}, {65, 46}),
        sf::IntRect({974, 80}, {65, 46}),
        sf::IntRect({859, 80}, {65, 46}),
        sf::IntRect({746, 80}, {65, 46}),
        sf::IntRect({629, 80}, {65, 46}),
        sf::IntRect({514, 80}, {65, 46}),
        sf::IntRect({398, 80}, {65, 46})
    };

    AnimationComponent* idleAnimation = new AnimationComponent(slimeIdleFrames, 0.2f);
    SpComp.setAnimation(idleAnimation);

    SpComp.setTexture("../../res/ProjetLibreMain/BlueSlimeSpriteSheet.png");
    SpComp.setPosition(200.f, 200.f);

    sf::FloatRect bounds = SpComp.getSprite().getGlobalBounds();
    mCollider = new ColliderComponent(bounds.position.x, bounds.position.y, bounds.size.x, bounds.size.y);
    mCollider2 = new ColliderComponent(400.f, 200.f, bounds.size.x, bounds.size.y);
}

void GameManager::OnRender() {
    Draw(mTimer);
}

void GameManager::Run() {
    OnInit();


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

