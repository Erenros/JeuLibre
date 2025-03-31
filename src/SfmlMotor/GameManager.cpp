#include "pch.h"
#include "GameManager.h"

GameManager::GameManager()
{
<<<<<<< Updated upstream


=======
	std::vector<sf::IntRect> idleFrames;
	//idleFrames.push_back(sf::IntRect({ 100, 40 }, { 60, 50 })); // Cadre 1
	idleFrames.push_back(sf::IntRect({ 180, 40 }, { 60, 50 })); // Cadre 2
	idleFrames.push_back(sf::IntRect({ 260, 40 }, { 60, 50 })); // Cadre 3 
	idleFrames.push_back(sf::IntRect({ 335, 40 }, { 60, 50 })); // Cadre 4
	idleFrames.push_back(sf::IntRect({ 410, 40 }, { 60, 50 })); // Cadre 5
	idleFrames.push_back(sf::IntRect({ 490, 40 }, { 60, 50 })); // Cadre 6 
	idleFrames.push_back(sf::IntRect({ 565, 40 }, { 60, 50 })); // Cadre 7
	idleFrames.push_back(sf::IntRect({ 640, 40 }, { 60, 50 })); // Cadre 8
	idleFrames.push_back(sf::IntRect({ 565, 40 }, { 60, 50 })); // Cadre 7
	idleFrames.push_back(sf::IntRect({ 490, 40 }, { 60, 50 })); // Cadre 6 
	idleFrames.push_back(sf::IntRect({ 410, 40 }, { 60, 50 })); // Cadre 5
	idleFrames.push_back(sf::IntRect({ 335, 40 }, { 60, 50 })); // Cadre 4
	idleFrames.push_back(sf::IntRect({ 260, 40 }, { 60, 50 })); // Cadre 3 
	// Ajoutez d'autres cadres selon vos besoins

	AnimationComponent* idleAnimation = new AnimationComponent(idleFrames, 0.2f); // 0.2f est le temps par cadre
	SpComp.setAnimation(idleAnimation);
>>>>>>> Stashed changes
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

}

void GameManager::Draw(const GameTimer& gt)
{
	window.clear(sf::Color::Blue);

	// draw here...



	// ... end the current frame
	window.display();
}

