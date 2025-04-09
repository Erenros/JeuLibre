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
	: mCollider(nullptr), mCollider2(nullptr), gameManager(new ECS_Manager()), showStatsWindow(false),
	  statsText(nullptr), levelText(nullptr), expText(nullptr), healthText(nullptr), 
	  attackText(nullptr), defenseText(nullptr), playerStatsSprite(nullptr)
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
}

GameManager::~GameManager() {
	delete mCollider;
	delete mCollider2;
	delete gameManager;
	delete statsText;
	delete levelText;
	delete expText;
	delete healthText;
	delete attackText;
	delete defenseText;
	delete playerStatsSprite;

	mCollider = nullptr;
	mCollider2 = nullptr;
	gameManager = nullptr;
	statsText = nullptr;
	levelText = nullptr;
	expText = nullptr;
	healthText = nullptr;
	attackText = nullptr;
	defenseText = nullptr;
	playerStatsSprite = nullptr;
}

void GameManager::OnInit() {
	window.create(sf::VideoMode({ 1200, 720 }), "My window");
	mTimer.Reset();
	mTimer.Start();

	// Charger la police pour les textes
	if (!mFont.openFromFile("../../res/SfmlMotor/Arial.ttf")) {
		std::cerr << "Erreur: Impossible de charger la police" << std::endl;
	}

	// Initialiser la fenêtre de statistiques
	statsBackground.setSize(sf::Vector2f(400, 500));
	statsBackground.setPosition({ 400, 110 });
	statsBackground.setFillColor(sf::Color(0, 0, 0, 230));
	statsBackground.setOutlineColor(sf::Color::White);
	statsBackground.setOutlineThickness(2);

	expBarBackground.setSize(sf::Vector2f(300, 20));
	expBarBackground.setPosition({ 450, 350 });
	expBarBackground.setFillColor(sf::Color(50, 50, 50));

	expBarFill.setSize(sf::Vector2f(0, 20));
	expBarFill.setPosition({ 450, 350 });
	expBarFill.setFillColor(sf::Color(0, 255, 0));

	// Initialiser les textes
	levelText = new sf::Text(mFont);
	levelText->setString("Niveau: 1");
	levelText->setCharacterSize(24);
	levelText->setFillColor(sf::Color::White);
	levelText->setPosition({ 450, 300 });

	expText = new sf::Text(mFont);
	expText->setString("Experience: 0/100");
	expText->setCharacterSize(18);
	expText->setFillColor(sf::Color::White);
	expText->setPosition({ 450, 380 });

	healthText = new sf::Text(mFont);
	healthText->setString("HP: 100/100");
	healthText->setCharacterSize(18);
	healthText->setFillColor(sf::Color::White);
	healthText->setPosition({ 450, 420 });

	attackText = new sf::Text(mFont);
	attackText->setString("Att: 10");
	attackText->setCharacterSize(18);
	attackText->setFillColor(sf::Color::White);
	attackText->setPosition({ 450, 450 });

	defenseText = new sf::Text(mFont);
	defenseText->setString("Def: 5");
	defenseText->setCharacterSize(18);
	defenseText->setFillColor(sf::Color::White);
	defenseText->setPosition({ 450, 480 });

	// Initialiser le sprite du joueur pour la fenêtre de stats
	playerStatsTexture = blackWizardTexture;
	playerStatsSprite = new sf::Sprite(playerStatsTexture);
	playerStatsSprite->setPosition({ 550, 150 });
	playerStatsSprite->setScale({ 2.0f, 2.0f });

	std::cout << "=== Chargement des textures ===" << std::endl;

	// Appliquer les textures aux sprites
	std::cout << "Application de la texture du Slime..." << std::endl;
	SpComp.setTexture(slimeTexture);
	SpComp.setPosition(100.f, 100.f);
	std::cout << "Position Slime: " << SpComp.getSprite().getPosition().x << ", " << SpComp.getSprite().getPosition().y << std::endl;
	std::cout << "Taille texture Slime: " << slimeTexture.getSize().x << "x" << slimeTexture.getSize().y << std::endl;

	std::cout << "Application de la texture du Black Wizard (Idle)..." << std::endl;
	SpComp2.setTexture(blackWizardTexture);
	SpComp2.setPosition(300.f, 100.f);
	std::cout << "Position Black Wizard Idle: " << SpComp2.getSprite().getPosition().x << ", " << SpComp2.getSprite().getPosition().y << std::endl;

	std::cout << "Application de la texture du Black Wizard (Walk)..." << std::endl;
	SpComp3.setTexture(blackWizardTexture);
	SpComp3.setPosition(500.f, 100.f);
	std::cout << "Position Black Wizard Walk: " << SpComp3.getSprite().getPosition().x << ", " << SpComp3.getSprite().getPosition().y << std::endl;

	std::cout << "Application de la texture du Black Wizard (Jump)..." << std::endl;
	SpComp4.setTexture(blackWizardTexture);
	SpComp4.setPosition(700.f, 100.f);
	std::cout << "Position Black Wizard Jump: " << SpComp4.getSprite().getPosition().x << ", " << SpComp4.getSprite().getPosition().y << std::endl;

	std::cout << "Application de la texture du Black Wizard (Attack)..." << std::endl;
	SpComp5.setTexture(blackWizardTexture);
	SpComp5.setPosition(900.f, 100.f);
	std::cout << "Position Black Wizard Attack: " << SpComp5.getSprite().getPosition().x << ", " << SpComp5.getSprite().getPosition().y << std::endl;

	std::cout << "Application de la texture du Hell Stage..." << std::endl;
	HellStage.setTexture(hellStageTexture, true);
	HellStage.setPosition(0.f, 0.f);
	std::cout << "Position Hell Stage: " << HellStage.getSprite().getPosition().x << ", " << HellStage.getSprite().getPosition().y << std::endl;

	std::cout << "Application de la texture du Background..." << std::endl;
	Background.setTexture(backgroundTexrure, true);
	Background.setPosition(0.f, 0.f);
	std::cout << "Position Background: " << Background.getSprite().getPosition().x << ", " << Background.getSprite().getPosition().y << std::endl;

	// Redimensionner le Background pour qu'il corresponde à la taille de la fenêtre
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

	// Animation du Black Wizard (Idle)
	std::vector<sf::IntRect> blackWizardIdleFrames = AnimationData::getBlackWizardIdleFrames();
	if (!blackWizardIdleFrames.empty()) {
		auto blackWizardIdleEntity = gameManager->createEntity("BlackWizardIdle");
		auto blackWizardIdleAnim = gameManager->addComponent<AnimationComponent>(blackWizardIdleEntity, blackWizardIdleFrames, 0.1f);
		if (blackWizardIdleAnim) {
			SpComp2.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardIdleAnim));
		}
	}

	// Animation du Black Wizard (Walk)
	std::vector<sf::IntRect> blackWizardWalkFrames = AnimationData::getBlackWizardWalkFrames();
	if (!blackWizardWalkFrames.empty()) {
		auto blackWizardWalkEntity = gameManager->createEntity("BlackWizardWalk");
		auto blackWizardWalkAnim = gameManager->addComponent<AnimationComponent>(blackWizardWalkEntity, blackWizardWalkFrames, 0.1f);
		if (blackWizardWalkAnim) {
			SpComp3.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardWalkAnim));
		}
	}

	// Animation du Black Wizard (Jump)
	std::vector<sf::IntRect> blackWizardJumpFrames = AnimationData::getBlackWizardJumpFrames();
	if (!blackWizardJumpFrames.empty()) {
		auto blackWizardJumpEntity = gameManager->createEntity("BlackWizardJump");
		auto blackWizardJumpAnim = gameManager->addComponent<AnimationComponent>(blackWizardJumpEntity, blackWizardJumpFrames, 0.1f);
		if (blackWizardJumpAnim) {
			SpComp4.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardJumpAnim));
		}
	}

	// Animation du Black Wizard (Attack)
	std::vector<sf::IntRect> blackWizardAttackFrames = AnimationData::getBlackWizardAttack1Frames();
	if (!blackWizardAttackFrames.empty()) {
		auto blackWizardAttackEntity = gameManager->createEntity("BlackWizardAttack");
		auto blackWizardAttackAnim = gameManager->addComponent<AnimationComponent>(blackWizardAttackEntity, blackWizardAttackFrames, 0.1f);
		if (blackWizardAttackAnim) {
			SpComp5.setAnimation(std::shared_ptr<AnimationComponent>(blackWizardAttackAnim));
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
	SpComp2.update(gt.DeltaTime());
	SpComp3.update(gt.DeltaTime());
	SpComp4.update(gt.DeltaTime());
	SpComp5.update(gt.DeltaTime());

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
		} else {
			lKeyPressed = false;
		}
		
		// Toggle de la fenêtre de statistiques avec la touche P
		static bool pKeyPressed = false;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P)) {
			if (!pKeyPressed) {
				pKeyPressed = true;
				ToggleStatsWindow();
			}
		} else {
			pKeyPressed = false;
		}
	}

	if (hellstage) {
		auto hellStageTransform = gameManager->getComponent<Transform>(hellstage);
		auto hellStageSprite = gameManager->getComponent<SpriteComponent>(hellstage);

		if (hellStageTransform && hellStageSprite) {
			hellStageSprite->setPosition(hellStageTransform->getPosition().x, hellStageTransform->getPosition().y);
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
}

void GameManager::Draw(const TimerSystem& gt) {
	window.clear(sf::Color::Blue);
	window.draw(Background.getSprite());

	if (hellstage) {
		auto hellStageSprite = gameManager->getComponent<SpriteComponent>(hellstage);
		if (hellStageSprite) {
			window.draw(hellStageSprite->getSprite());
		}
	}

	// Dessin des sprites
	window.draw(SpComp.getSprite());
	window.draw(SpComp2.getSprite());
	window.draw(SpComp3.getSprite());
	window.draw(SpComp4.getSprite());
	window.draw(SpComp5.getSprite());

	// Dessin du joueur
	if (player) {
		auto playerSprite = gameManager->getComponent<SpriteComponent>(player);
		if (playerSprite) {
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
	
	// Dessiner la fenêtre de statistiques si elle est active
	if (showStatsWindow && player) {
		DrawStatsWindow();
	}

	window.display();
}

void GameManager::ToggleStatsWindow() {
	showStatsWindow = !showStatsWindow;
	
	if (showStatsWindow) {
		std::cout << "Fenêtre de statistiques ouverte" << std::endl;
	} else {
		std::cout << "Fenêtre de statistiques fermée" << std::endl;
	}
}

void GameManager::DrawStatsWindow() {
	// Dessiner le fond de la fenêtre
	window.draw(statsBackground);
	
	// Dessiner le sprite du joueur en animation idle
	// Utiliser l'animation idle du Black Wizard
	std::vector<sf::IntRect> idleFrames = AnimationData::getBlackWizardIdleFrames();
	if (!idleFrames.empty()) {
		static int currentFrame = 0;
		static float frameTimer = 0.0f;
		frameTimer += mTimer.DeltaTime();
		
		if (frameTimer >= 0.1f) {
			frameTimer = 0.0f;
			currentFrame = (currentFrame + 1) % idleFrames.size();
		}
		
		playerStatsSprite->setTextureRect(idleFrames[currentFrame]);
	}
	
	window.draw(*playerStatsSprite);
	
	// Récupérer les statistiques du joueur
	auto playerScript = gameManager->getScript<PlayerScript>(player);
	if (playerScript) {
		// Mettre à jour les textes avec les statistiques actuelles
		std::stringstream ss;
		
		// Niveau
		ss << "Niveau: " << playerScript->getLevel();
		levelText->setString(ss.str());
		
		// Expérience
		ss.str("");
		ss << "Exp: " << playerScript->getExperience() << "/" << playerScript->getExperienceToNextLevel();
		expText->setString(ss.str());
		
		// Barre d'expérience
		float expPercentage = static_cast<float>(playerScript->getExperience()) / playerScript->getExperienceToNextLevel();
		expBarFill.setSize(sf::Vector2f(300 * expPercentage, 20));
		
		// Santé
		ss.str("");
		ss << "HP: " << playerScript->getCurrentHealth() << "/" << playerScript->getMaxHealth();
		healthText->setString(ss.str());
		
		// Attaque
		ss.str("");
		ss << "Att: " << playerScript->getAttack();
		attackText->setString(ss.str());
		
		// Défense
		ss.str("");
		ss << "Def: " << playerScript->getDefense();
		defenseText->setString(ss.str());
		
		// Dessiner les éléments
		window.draw(expBarBackground);
		window.draw(expBarFill);
		window.draw(*levelText);
		window.draw(*expText);
		window.draw(*healthText);
		window.draw(*attackText);
		window.draw(*defenseText);
	}
}

Entity* GameManager::CreatePlayer(ECS_Manager* ecsManager)
{
	std::cout << "Creating Player..." << std::endl;
	player = ecsManager->createEntity("Player");

	// Position initiale du joueur - doit correspondre à la position Y dans l'état de saut
	float initialPosX = 600.0f;
	float initialPosY = 405.0f;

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

	// Ajouter le collider
	auto playerCollider = ecsManager->addComponent<ColliderComponent>(player);

	// Ajouter le script du joueur qui gère la machine à états
	PlayerScript* ps = ecsManager->addScript<PlayerScript>(player);

	std::cout << "Player created successfully" << std::endl;
	return player;
}

Entity* GameManager::CreateHellStage(ECS_Manager* ecsManager)
{
	std::cout << "Creating HellStage..." << std::endl;
	hellstage = ecsManager->createEntity("HellStage");

	float initialPosX = 0.0f;
	float initialPosY = -350.0f;

	auto hellstageTransform = ecsManager->addComponent<Transform>(hellstage);
	hellstageTransform->setPosition(initialPosX, initialPosY);

	auto hellstageSprite = ecsManager->addComponent<SpriteComponent>(hellstage);
	hellstageSprite->setTexture(hellStageTexture, true);
	hellstageSprite->setPosition(initialPosX, initialPosY);

	//sf::Vector2u textureSize = hellStageTexture.getSize();

	auto hellstageCollider = ecsManager->addComponent<ColliderComponent>(hellstage);
	hellstageCollider->setCollisionMode(CollisionMode::ColorBased);

	hellstageCollider->updateFromSprite(hellstageSprite->getSprite());

	std::vector<sf::Color> allowedColors = { sf::Color::Blue };

	if (!hellstageCollider->loadColorCollisionDataFromTexture(hellStageTexture, allowedColors))
	{
		std::cerr << "Erreur : Impossible de charger les données de collision pour le HellStage." << std::endl;
	}

	HellStageScript* stageScript = ecsManager->addScript<HellStageScript>(hellstage);
	stageScript->start();

	std::cout << "HellStage created successfully" << std::endl;
	return hellstage;
}