#include "pch.h"
#include "GameManager.h"

GameManager::GameManager()
{

	std::vector<sf::IntRect> SlimeIdleFrames;
	//idleFrames.push_back(sf::IntRect({ 100, 40 }, { 60, 50 })); // Cadre 1
	SlimeIdleFrames.push_back(sf::IntRect({ 180, 40 }, { 60, 50 })); // Cadre 2
	SlimeIdleFrames.push_back(sf::IntRect({ 260, 40 }, { 60, 50 })); // Cadre 3 
	SlimeIdleFrames.push_back(sf::IntRect({ 335, 40 }, { 60, 50 })); // Cadre 4
	SlimeIdleFrames.push_back(sf::IntRect({ 410, 40 }, { 60, 50 })); // Cadre 5
	SlimeIdleFrames.push_back(sf::IntRect({ 490, 40 }, { 60, 50 })); // Cadre 6 
	SlimeIdleFrames.push_back(sf::IntRect({ 565, 40 }, { 60, 50 })); // Cadre 7
	SlimeIdleFrames.push_back(sf::IntRect({ 640, 40 }, { 60, 50 })); // Cadre 8
	SlimeIdleFrames.push_back(sf::IntRect({ 565, 40 }, { 60, 50 })); // Cadre 7
	SlimeIdleFrames.push_back(sf::IntRect({ 490, 40 }, { 60, 50 })); // Cadre 6 
	SlimeIdleFrames.push_back(sf::IntRect({ 410, 40 }, { 60, 50 })); // Cadre 5
	SlimeIdleFrames.push_back(sf::IntRect({ 335, 40 }, { 60, 50 })); // Cadre 4
	SlimeIdleFrames.push_back(sf::IntRect({ 260, 40 }, { 60, 50 })); // Cadre 3 
	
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


	SpComp.setTexture("../../res/ProjetLibreMain/BlueSlimeSpriteSheet1.png");
	SpComp.setPosition(200, 200);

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



void GameManager::Update(const GameTimer& gt)
{

	//Update


	// Physics and collisions
	//UpdatePhysics();


	// Delete destroyed entities

	// Mettre à jour l'animation
	SpComp.update(gt.DeltaTime());

}

void GameManager::Draw(const GameTimer& gt)
{
	window.clear(sf::Color::Blue);

	// Mettre à jour l'animation avant de dessiner
	SpComp.update(gt.DeltaTime());

	// Dessiner le sprite
	window.draw(SpComp.getSprite());

	// ... fin du cadre actuel
	window.display();
}

