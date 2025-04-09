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
	: mCollider(nullptr), mCollider2(nullptr), gameManager(new ECS_Manager()), interfaceSystem(nullptr), cameraSystem(nullptr)
{
	// Charger les textures
	if (!slimeTexture.loadFromFile(AnimationData::getSlimeSpritePath())) {
		std::cerr << "Erreur: Impossible de charger la texture du Slime" << std::endl;
	}
	if (!blackWizardTexture.loadFromFile(AnimationData::getBlackWizardSpritePath())) {
		std::cerr << "Erreur: Impossible de charger la texture du Black Wizard" << std::endl;
	}

	if (!backgroundTexrure.loadFromFile(AnimationData::getBackgroundSprite())) {
		std::cerr << "Erreur: Impossible de charger la texture du Background" << std::endl;
	}
}

GameManager::~GameManager() {
	delete mCollider;
	delete mCollider2;
	delete gameManager;
	delete interfaceSystem;
	delete cameraSystem;

	mCollider = nullptr;
	mCollider2 = nullptr;
	gameManager = nullptr;
	interfaceSystem = nullptr;
	cameraSystem = nullptr;
}

void GameManager::OnInit() {
	window.create(sf::VideoMode({ 1200, 720 }), "My window");
	mTimer.Reset();
	mTimer.Start();

	// Initialiser la vue de la caméra
	gameView = window.getDefaultView();
	cameraSystem = new CameraSystem(gameView, gameManager);
	cameraSystem->setDeadzone(sf::Vector2f(50.f, 50.f));
	cameraSystem->setLerpFactor(0.05f);
	cameraSystem->setOffset(sf::Vector2f(0.f, -100.f));

	// Charger la police pour les textes
	if (!mFont.openFromFile("../../res/SfmlMotor/Arial.ttf")) {
		std::cerr << "Erreur: Impossible de charger la police" << std::endl;
	}

	// Initialiser le système d'interface
	interfaceSystem = new InterfaceSystem(mFont);
	interfaceSystem->setGameView(&gameView);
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
	std::cout << "Position Slime: " << SpComp.getSprite().getPosition().x << ", " << SpComp.getSprite().getPosition().y << std::endl;
	std::cout << "Taille texture Slime: " << slimeTexture.getSize().x << "x" << slimeTexture.getSize().y << std::endl;

    std::cout << "Application de la texture du Background..." << std::endl;
    Background.setTexture(backgroundTexrure, true);
    Background.setPosition(0.f, 0.f);
    std::cout << "Position Background: " << Background.getSprite().getPosition().x << ", " << Background.getSprite().getPosition().y << std::endl;

    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u textureSize = backgroundTexrure.getSize();
    Background.setScale(
        static_cast<float>(windowSize.x) / textureSize.x,
        static_cast<float>(windowSize.y) / textureSize.y
    );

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
	player = CreatePlayer(gameManager);
	blueSlime = CreateBlueSlime(gameManager);
	playerPlatform = CreatePlayerPlatform(gameManager);

	// Configurer la caméra pour suivre le joueur
	if (cameraSystem) {
		cameraSystem->setTarget(player);
		cameraSystem->start();
	}

	// Démarrer les systèmes dans l'ordre
	std::cout << "Starting systems..." << std::endl;
	timerSystem->start();
	std::cout << "TimerSystem started" << std::endl;
	animSystem->start();
	std::cout << "AnimationSystem started" << std::endl;
	collisionSystem->start();
	std::cout << "CollisionSystem started" << std::endl;
	inputSystem->start();
	std::cout << "InputSystem started" << std::endl;
	syncSystem->start();
	std::cout << "MovementSyncSystem started" << std::endl;
	if (stateMachineSystem) {
		stateMachineSystem->start();
		std::cout << "StateMachineSystem started" << std::endl;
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
		//if (player && frameCount % 30 == 0) {
		//	auto stateMachine = gameManager->getComponent<StateMachineComponent>(player);
		//	if (stateMachine) {
		//		std::string currentState = stateMachine->getCurrentStateName();
		//		if (!currentState.empty() && currentState != lastState) {
		//			std::cout << "etat actuel: " << currentState << std::endl;
		//			lastState = currentState;
		//		}
		//	}
		//}

		// Mise à jour avec le deltaTime correct
		// std::cout << "DeltaTime: " << deltaTime << std::endl;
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

		// Test du système de niveau avec la touche L
		static bool lKeyPressed = false;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L)) {
			if (!lKeyPressed) {
				lKeyPressed = true;

				// Récupérer le script du joueur
				auto playerScript = gameManager->getScript<PlayerScript>(player);
				if (playerScript) {
					// Ajouter de l'expérience pour tester le système de niveau
					playerScript->gainExperience(50);

					// Afficher les statistiques actuelles
					std::cout << "Statistiques actuelles du joueur:" << std::endl;
					std::cout << "Niveau: " << playerScript->getLevel() << std::endl;
					std::cout << "Exp: " << playerScript->getExperience() << "/" << playerScript->getExperienceToNextLevel() << std::endl;
					std::cout << "HP: " << playerScript->getCurrentHealth() << "/" << playerScript->getMaxHealth() << std::endl;
					std::cout << "Att: " << playerScript->getAttack() << std::endl;
					std::cout << "Def: " << playerScript->getDefense() << std::endl;
				}
			}
		}
		else {
			lKeyPressed = false;
		}

		// Debug - Gestion de la vie du joueur
		static bool hKeyPressed = false;
		static bool jKeyPressed = false;

		// Touche H pour soigner le joueur
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::H)) {
			if (!hKeyPressed && player) {
				hKeyPressed = true;
				auto lifeComponent = gameManager->getComponent<Life>(player);
				if (lifeComponent) {
					lifeComponent->heal(20);
					std::cout << "Soin appliqué! Vie actuelle: " << lifeComponent->getCurrentHealth() 
							 << "/" << lifeComponent->getMaxHealth() << std::endl;
				}
			}
		}
		else {
			hKeyPressed = false;
		}

		// Touche J pour infliger des dégâts au joueur
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::J)) {
			if (!jKeyPressed && player) {
				jKeyPressed = true;
				auto lifeComponent = gameManager->getComponent<Life>(player);
				if (lifeComponent) {
					lifeComponent->takeDamage(15);
					std::cout << "Dégâts infligés! Vie actuelle: " << lifeComponent->getCurrentHealth() 
							 << "/" << lifeComponent->getMaxHealth() << std::endl;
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

	// Mise à jour des collisions
	sf::Vector2f pos = SpComp.getSprite().getPosition();
	mCollider->setPosition(pos.x, pos.y);

	if (mCollider->isCollidingWith(*mCollider2)) {
		Entity entityA("Player", 1);
		Entity entityB("Obstacle", 2);
		CollisionEvent collisionEvent(&entityA, &entityB);
	}

	// Mise à jour de l'interface
	if (player) {
		auto lifeComponent = gameManager->getComponent<Life>(player);
		if (lifeComponent) {
			interfaceSystem->update(lifeComponent, gt.DeltaTime());
		}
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

	// Mettre à jour la caméra
	if (cameraSystem) {
		cameraSystem->update();
	}
}

void GameManager::Draw(const TimerSystem& gt) {
	window.clear(sf::Color::Black);
	
	// Appliquer la vue de la caméra
	if (cameraSystem) {
		window.setView(gameView);
	}

	window.draw(Background.getSprite());

	// Dessiner la plateforme sous le joueur
	if (playerPlatform) {
		// Créer un rectangle pour la plateforme
		sf::RectangleShape platformShape;
		platformShape.setSize(sf::Vector2f(400.0f, 30.0f)); // Ajusté pour correspondre au collider
		platformShape.setFillColor(sf::Color(100, 100, 100));
		
		// Positionner le rectangle
		auto platformTransform = gameManager->getComponent<Transform>(playerPlatform);
		if (platformTransform) {
			platformShape.setPosition({ platformTransform->getPosition().x, platformTransform->getPosition().y });
		}
		
		// Dessiner le rectangle
		window.draw(platformShape);

		// Dessiner le collider de la plateforme
		auto platformCollider = gameManager->getComponent<ColliderComponent>(playerPlatform);
		if (platformCollider) {
			const sf::FloatRect& platformBounds = platformCollider->getBoundingBox();
			sf::RectangleShape platformHitbox;
			platformHitbox.setPosition(sf::Vector2f(platformBounds.position.x, platformBounds.position.y));
			platformHitbox.setSize(sf::Vector2f(platformBounds.size.x, platformBounds.size.y));
			platformHitbox.setFillColor(sf::Color::Transparent);
			platformHitbox.setOutlineColor(sf::Color::Blue);
			platformHitbox.setOutlineThickness(1.f);
			window.draw(platformHitbox);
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

	// Dessin des sprites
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

	// Dessiner l'interface
	interfaceSystem->draw(window);

	window.display();
}

Entity* GameManager::CreatePlayer(ECS_Manager* ecsManager)
{
	std::cout << "Creating Player..." << std::endl;
	player = ecsManager->createEntity("Player");

	// Position initiale du joueur - doit correspondre à la position Y dans l'état de saut
	float initialPosX = 600.0f;
	float initialPosY = 355.0f;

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

	// Ajouter les statistiques du joueur avec le système de niveau
	auto playerStats = ecsManager->addComponent<Life>(player, 100);

	// Afficher les statistiques initiales du joueur
	std::cout << "Statistiques initiales du joueur:" << std::endl;
	std::cout << "Niveau: " << playerStats->getLevel() << std::endl;
	std::cout << "Expérience: " << playerStats->getExperience() << "/" << playerStats->getExperienceToNextLevel() << std::endl;
	std::cout << "Santé: " << playerStats->getCurrentHealth() << "/" << playerStats->getMaxHealth() << std::endl;
	std::cout << "Attaque: " << playerStats->getAttack() << std::endl;
	std::cout << "Défense: " << playerStats->getDefense() << std::endl;

	// Ajouter le collider avec une taille spécifique
	auto playerCollider = ecsManager->addComponent<ColliderComponent>(player);
	playerCollider->setPosition(initialPosX, initialPosY);
	playerCollider->setSize(32.0f, 48.0f); // Taille approximative du sprite du joueur
	playerCollider->setBoundingBox(sf::FloatRect({initialPosX, initialPosY}, {32.0f, 48.0f}));

	// Ajouter le script du joueur qui gère la machine à états
	PlayerScript* ps = ecsManager->addScript<PlayerScript>(player);

	std::cout << "Player created successfully" << std::endl;
	return player;
}

Entity* GameManager::CreateBlueSlime(ECS_Manager* ecsManager)
{
	std::cout << "Creating Blue Slime..." << std::endl;
	blueSlime = ecsManager->createEntity("BlueSlime");

	// Position initiale du slime
	float initialPosX = 300.0f;
	float initialPosY = 455.0f;

	// Ajouter le composant de transformation
	auto slimeTransform = ecsManager->addComponent<Transform>(blueSlime);
	slimeTransform->setPosition(initialPosX, initialPosY);

	// Ajouter le composant de sprite
	auto slimeSprite = ecsManager->addComponent<SpriteComponent>(blueSlime);
	slimeSprite->setTexture(slimeTexture);
	slimeSprite->setPosition(initialPosX, initialPosY);

	// Ajouter le composant d'animation avec l'animation idle par défaut
	std::vector<sf::IntRect> idleFrames = AnimationData::getSlimeIdleFrames();
	auto slimeAnimation = ecsManager->addComponent<AnimationComponent>(blueSlime, idleFrames, 0.1f);
	slimeSprite->setAnimation(std::shared_ptr<AnimationComponent>(slimeAnimation, [](AnimationComponent*) {}));

	// Ajouter les statistiques du slime
	auto slimeStats = ecsManager->addComponent<Life>(blueSlime, 50);

	// Ajouter le collider
	auto slimeCollider = ecsManager->addComponent<ColliderComponent>(blueSlime);

	// Ajouter le script du slime qui gère la machine à états
	BlueSlimeScript* slimeScript = ecsManager->addScript<BlueSlimeScript>(blueSlime);

	std::cout << "Blue Slime created successfully" << std::endl;
	return blueSlime;
}

Entity* GameManager::CreatePlayerPlatform(ECS_Manager* ecsManager)
{
	std::cout << "Creating Player Platform..." << std::endl;
	playerPlatform = ecsManager->createEntity("PlayerPlatform");

	// Position initiale de la plateforme - sous le joueur
	float initialPosX = 600.0f;
	float initialPosY = 650.0f;
	float platformWidth = 400.0f;
	float platformHeight = 30.0f;

	// Ajouter le composant de transformation
	auto platformTransform = ecsManager->addComponent<Transform>(playerPlatform);
	platformTransform->setPosition(initialPosX, initialPosY);

	// Ajouter le composant de sprite
	auto platformSprite = ecsManager->addComponent<SpriteComponent>(playerPlatform);
	
	// Créer un rectangle pour la plateforme
	sf::RectangleShape platformShape;
	platformShape.setSize(sf::Vector2f(platformWidth, platformHeight));
	platformShape.setFillColor(sf::Color(100, 100, 100));
	platformShape.setPosition({ initialPosX, initialPosY });
	
	// Ajouter le collider avec les dimensions exactes de la plateforme
	auto platformCollider = ecsManager->addComponent<ColliderComponent>(playerPlatform);
	platformCollider->setPosition(initialPosX, initialPosY);
	platformCollider->setSize(platformWidth, platformHeight);
	platformCollider->setBoundingBox(sf::FloatRect({initialPosX, initialPosY}, {platformWidth, platformHeight}));

	std::cout << "Platform Collider initialized at: " << initialPosX << ", " << initialPosY << std::endl;
	std::cout << "Platform size: " << platformWidth << " x " << platformHeight << std::endl;

	return playerPlatform;
}