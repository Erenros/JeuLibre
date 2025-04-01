#include "pch.h"
#include "GameManager.h"

GameManager::GameManager()
{

	std::vector<sf::IntRect> SlimeIdleFrames;
	//SlimeIdleFrames.push_back(sf::IntRect({ 166, 80 }, { 65, 50 })); // Cadre 1
	SlimeIdleFrames.push_back(sf::IntRect({ 278, 80 }, { 65, 46 })); // Cadre 2 
	SlimeIdleFrames.push_back(sf::IntRect({ 398, 80 }, { 65, 46 })); // Cadre 3
	SlimeIdleFrames.push_back(sf::IntRect({ 514, 80 }, { 65, 46 })); // Cadre 4
	SlimeIdleFrames.push_back(sf::IntRect({ 629, 80 }, { 65, 46 })); // Cadre 5 
	SlimeIdleFrames.push_back(sf::IntRect({ 746, 80 }, { 65, 46 })); // Cadre 6
	SlimeIdleFrames.push_back(sf::IntRect({ 859, 80 }, { 65, 46 })); // Cadre 7
	SlimeIdleFrames.push_back(sf::IntRect({ 974, 80 }, { 65, 46 })); // Cadre 8
	SlimeIdleFrames.push_back(sf::IntRect({ 859, 80 }, { 65, 46 })); // Cadre 7
	SlimeIdleFrames.push_back(sf::IntRect({ 746, 80 }, { 65, 46 })); // Cadre 6
	SlimeIdleFrames.push_back(sf::IntRect({ 629, 80 }, { 65, 46 })); // Cadre 5 
	SlimeIdleFrames.push_back(sf::IntRect({ 514, 80 }, { 65, 46 })); // Cadre 4
	SlimeIdleFrames.push_back(sf::IntRect({ 398, 80 }, { 65, 46 })); // Cadre 3


	AnimationComponent* idleAnimation = new AnimationComponent(SlimeIdleFrames, 0.2f); // 0.2f est le temps par cadre
	SpComp.setAnimation(idleAnimation);
}


void GameManager::Run()
{
	window.create(sf::VideoMode({ 1200, 720 }), "My window");

	mTimer.Reset();

	//if (mpWindow == nullptr)
	//{
	//	std::cout << "Window not created, creating default window" << std::endl;
	//	CreateWindow(1280, 720, "Default window");
	//}


	SpComp.setTexture("../../res/ProjetLibreMain/BlueSlimeSpriteSheet.png");
	SpComp.setPosition(200, 200);

	sf::FloatRect bounds = SpComp.getSprite().getGlobalBounds();
	mCollider = new ColliderComponent(bounds.position.x, bounds.position.y, bounds.size.x, bounds.size.y);
	mCollider2 = new ColliderComponent(400.f, 200.f, bounds.size.x, bounds.size.y);
	// run the program as long as the window is open
	while (window.isOpen())
	{

		mTimer.Tick();

		// check all the window's events that were triggered since the last iteration of the loop
		while (const std::optional event = window.pollEvent())
		{
			// "close requested" event: we close the window
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		Update(mTimer);
		Draw(mTimer);
	}


}



void GameManager::Update(const TimerSystem& gt)
{
	// Mise à jour de l'animation
	SpComp.update(gt.DeltaTime());

	// Mise à jour de la position du collider pour qu'elle corresponde à celle du sprite
	sf::Vector2f pos = SpComp.getSprite().getPosition();
	mCollider->setPosition(pos.x, pos.y);

	if (mCollider->isCollidingWith(*mCollider2))
	{
		// Déclencher l'événement de collision avec des entités fictives
		Entity entityA("Player", 1);
		Entity entityB("Obstacle", 2);

		CollisionEvent collisionEvent(&entityA, &entityB);

		std::cout << "Collision détectée et événement déclenché !" << std::endl;
	}
}

void GameManager::Draw(const TimerSystem& gt)
{
	window.clear(sf::Color::Blue);

	// Mise à jour de l'animation avant de dessiner
	SpComp.update(gt.DeltaTime());
	window.draw(SpComp.getSprite());

	// Dessiner une représentation visuelle du collider (rectangle rouge)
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

