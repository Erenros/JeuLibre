#include "pch.h"
#include "GameManager.h"

GameManager::GameManager()
{
	std::vector<sf::IntRect> idleFrames;
	idleFrames.push_back(sf::IntRect({ 100, 40 }, { 60, 50 })); // Cadre 1
	idleFrames.push_back(sf::IntRect({ 180, 40 }, { 60, 50 })); // Cadre 2
	idleFrames.push_back(sf::IntRect({ 260, 40 }, { 60, 50 })); // Cadre 3 
	idleFrames.push_back(sf::IntRect({ 340, 40 }, { 60, 50 })); // Cadre 4
	idleFrames.push_back(sf::IntRect({ 420, 40 }, { 60, 50 })); // Cadre 5
	idleFrames.push_back(sf::IntRect({ 500, 40 }, { 60, 50 })); // Cadre 6 
	idleFrames.push_back(sf::IntRect({ 580, 40 }, { 60, 50 })); // Cadre 7
	idleFrames.push_back(sf::IntRect({ 660, 40 }, { 60, 50 })); // Cadre 8
	// Ajoutez d'autres cadres selon vos besoins

	AnimationComponent* idleAnimation = new AnimationComponent(idleFrames, 0.2f); // 0.1f est le temps par cadre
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


	SpComp.setTexture("../../res/ProjetLibreMain/BlueSlimeSpriteSheet1.png");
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

