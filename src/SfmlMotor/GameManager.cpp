#include "pch.h"
#include "GameManager.h"

GameManager::GameManager()
{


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

