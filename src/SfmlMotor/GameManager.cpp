#include "pch.h"
#include "GameManager.h"

GameManager::GameManager()
{
	//Slime idle Animation
	{
		std::vector<sf::IntRect> SlimeIdleFrames;


		SlimeIdleFrames.push_back(sf::IntRect({ 278, 92 }, { 65, 46 })); // Cadre 2 
		SlimeIdleFrames.push_back(sf::IntRect({ 398, 92 }, { 65, 46 })); // Cadre 3
		SlimeIdleFrames.push_back(sf::IntRect({ 514, 92 }, { 65, 46 })); // Cadre 4
		SlimeIdleFrames.push_back(sf::IntRect({ 629, 92 }, { 65, 46 })); // Cadre 5 
		SlimeIdleFrames.push_back(sf::IntRect({ 746, 92 }, { 65, 46 })); // Cadre 6
		SlimeIdleFrames.push_back(sf::IntRect({ 859, 92 }, { 65, 46 })); // Cadre 7
		SlimeIdleFrames.push_back(sf::IntRect({ 974, 92 }, { 65, 46 })); // Cadre 8
		SlimeIdleFrames.push_back(sf::IntRect({ 859, 92 }, { 65, 46 })); // Cadre 7
		SlimeIdleFrames.push_back(sf::IntRect({ 746, 92 }, { 65, 46 })); // Cadre 6
		SlimeIdleFrames.push_back(sf::IntRect({ 629, 92 }, { 65, 46 })); // Cadre 5 
		SlimeIdleFrames.push_back(sf::IntRect({ 514, 92 }, { 65, 46 })); // Cadre 4
		SlimeIdleFrames.push_back(sf::IntRect({ 398, 92 }, { 65, 46 })); // Cadre 3


		AnimationComponent* SlimeidleAnimation = new AnimationComponent(SlimeIdleFrames, 0.2f); // 0.2f est le temps par cadre
		SpComp.setAnimation(SlimeidleAnimation);
	}

	// Black Wizard idle Animation
	{
		std::vector<sf::IntRect> BlackWizardIdleFrames;


		BlackWizardIdleFrames.push_back(sf::IntRect({ 150, 42 }, { 70, 82 })); // Cadre 1 
		BlackWizardIdleFrames.push_back(sf::IntRect({ 265, 42 }, { 70, 82 })); // Cadre 2 
		BlackWizardIdleFrames.push_back(sf::IntRect({ 380, 42 }, { 70, 82 })); // Cadre 3
		BlackWizardIdleFrames.push_back(sf::IntRect({ 495, 42 }, { 70, 82 })); // Cadre 4
		BlackWizardIdleFrames.push_back(sf::IntRect({ 609, 42 }, { 70, 82 })); // Cadre 5 
		BlackWizardIdleFrames.push_back(sf::IntRect({ 724, 42 }, { 70, 82 })); // Cadre 6
		BlackWizardIdleFrames.push_back(sf::IntRect({ 839, 42 }, { 70, 82 })); // Cadre 7
		BlackWizardIdleFrames.push_back(sf::IntRect({ 955, 42 }, { 70, 82 })); // Cadre 8



		AnimationComponent* BlackWizardidleAnimation = new AnimationComponent(BlackWizardIdleFrames, 0.2f); // 0.2f est le temps par cadre
		SpComp2.setAnimation(BlackWizardidleAnimation);
	}

	// Black Wizard walk Animation
	{
		std::vector<sf::IntRect> BlackWizardWalkFrames;


		BlackWizardWalkFrames.push_back(sf::IntRect({ 167, 182 }, { 66, 82 })); // Cadre 1 
		BlackWizardWalkFrames.push_back(sf::IntRect({ 282, 182 }, { 66, 82 })); // Cadre 2 
		BlackWizardWalkFrames.push_back(sf::IntRect({ 397, 182 }, { 66, 82 })); // Cadre 3
		BlackWizardWalkFrames.push_back(sf::IntRect({ 512, 182 }, { 66, 82 })); // Cadre 4
		BlackWizardWalkFrames.push_back(sf::IntRect({ 626, 182 }, { 66, 82 })); // Cadre 5 
		BlackWizardWalkFrames.push_back(sf::IntRect({ 741, 182 }, { 66, 82 })); // Cadre 6
		BlackWizardWalkFrames.push_back(sf::IntRect({ 856, 182 }, { 66, 82 })); // Cadre 7



		AnimationComponent* BlackWizardwalkAnimation = new AnimationComponent(BlackWizardWalkFrames, 0.2f); // 0.2f est le temps par cadre
		SpComp3.setAnimation(BlackWizardwalkAnimation);
	}

	// Black Wizard jump Animation
	{
		std::vector<sf::IntRect> BlackWizardJumpFrames;


		BlackWizardJumpFrames.push_back(sf::IntRect({ 151, 972 }, { 72, 90 })); // Cadre 1 
		BlackWizardJumpFrames.push_back(sf::IntRect({ 151, 972 }, { 72, 90 })); // Cadre 1 
		BlackWizardJumpFrames.push_back(sf::IntRect({ 266, 972 }, { 72, 90 })); // Cadre 2 
		BlackWizardJumpFrames.push_back(sf::IntRect({ 385, 972 }, { 72, 90 })); // Cadre 3
		BlackWizardJumpFrames.push_back(sf::IntRect({ 385, 972 }, { 72, 90 })); // Cadre 3
		BlackWizardJumpFrames.push_back(sf::IntRect({ 506, 957 }, { 72, 90 })); // Cadre 4*
		BlackWizardJumpFrames.push_back(sf::IntRect({ 506, 957 }, { 72, 90 })); // Cadre 4*
		BlackWizardJumpFrames.push_back(sf::IntRect({ 621, 950 }, { 72, 90 })); // Cadre 5*
		BlackWizardJumpFrames.push_back(sf::IntRect({ 621, 950 }, { 72, 90 })); // Cadre 5*
		BlackWizardJumpFrames.push_back(sf::IntRect({ 621, 950 }, { 72, 90 })); // Cadre 5*
		BlackWizardJumpFrames.push_back(sf::IntRect({ 746, 965 }, { 83, 90 })); // Cadre 6
		BlackWizardJumpFrames.push_back(sf::IntRect({ 746, 965 }, { 83, 90 })); // Cadre 6
		BlackWizardJumpFrames.push_back(sf::IntRect({ 746, 965 }, { 83, 90 })); // Cadre 6
		BlackWizardJumpFrames.push_back(sf::IntRect({ 746, 965 }, { 83, 90 })); // Cadre 6
		BlackWizardJumpFrames.push_back(sf::IntRect({ 853, 970 }, { 75, 90 })); // Cadre 7
		BlackWizardJumpFrames.push_back(sf::IntRect({ 853, 970 }, { 75, 90 })); // Cadre 7
		BlackWizardJumpFrames.push_back(sf::IntRect({ 963, 970 }, { 75, 90 })); // Cadre 8
		BlackWizardJumpFrames.push_back(sf::IntRect({ 963, 970 }, { 75, 90 })); // Cadre 8



		AnimationComponent* BlackWizardjumpAnimation = new AnimationComponent(BlackWizardJumpFrames, 0.2f); // 0.2f est le temps par cadre
		SpComp4.setAnimation(BlackWizardjumpAnimation);
	}



	// Black Wizard attack 1 Animation
	{
		std::vector<sf::IntRect> BlackWizardAttack1Frames;


		BlackWizardAttack1Frames.push_back(sf::IntRect({ 157, 402 }, { 114, 120 })); // Cadre 1 
		BlackWizardAttack1Frames.push_back(sf::IntRect({ 272, 402 }, { 114, 120 })); // Cadre 2 
		BlackWizardAttack1Frames.push_back(sf::IntRect({ 387, 402 }, { 114, 120 })); // Cadre 3
		BlackWizardAttack1Frames.push_back(sf::IntRect({ 502, 402 }, { 114, 120 })); // Cadre 4
		BlackWizardAttack1Frames.push_back(sf::IntRect({ 616, 402 }, { 114, 120 })); // Cadre 5 
		BlackWizardAttack1Frames.push_back(sf::IntRect({ 731, 402 }, { 114, 120 })); // Cadre 6
		BlackWizardAttack1Frames.push_back(sf::IntRect({ 846, 402 }, { 114, 120 })); // Cadre 7
	


		AnimationComponent* BlackWizardattack1Animation = new AnimationComponent(BlackWizardAttack1Frames, 0.2f); // 0.2f est le temps par cadre
		SpComp5.setAnimation(BlackWizardattack1Animation);
	}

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
	SpComp.setPosition(600, 200);

	SpComp2.setTexture("../../res/ProjetLibreMain/BlackWizardSpriteSheet.png");
	SpComp2.setPosition(200, 200);

	SpComp3.setTexture("../../res/ProjetLibreMain/BlackWizardSpriteSheet.png");
	SpComp3.setPosition(200, 300);

	SpComp4.setTexture("../../res/ProjetLibreMain/BlackWizardSpriteSheet.png");
	SpComp4.setPosition(200, 400);

	SpComp5.setTexture("../../res/ProjetLibreMain/BlackWizardSpriteSheet.png");
	SpComp5.setPosition(200, 500);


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
	SpComp2.update(gt.DeltaTime());
	SpComp3.update(gt.DeltaTime());
	SpComp4.update(gt.DeltaTime());
	SpComp5.update(gt.DeltaTime());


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

	SpComp2.update(gt.DeltaTime());
	window.draw(SpComp2.getSprite());

	SpComp3.update(gt.DeltaTime());
	window.draw(SpComp3.getSprite());

	SpComp4.update(gt.DeltaTime());
	window.draw(SpComp4.getSprite());

	SpComp5.update(gt.DeltaTime());
	window.draw(SpComp5.getSprite());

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

