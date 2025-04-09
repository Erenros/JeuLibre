#include "pch.h"
#include "LevelSystem.h"
#include "Transform.h"
#include "ColliderComponent.h"
#include "SpriteComponent.h"
#include "BlueSlimeScript.h"
#include "AnimationData.h"

LevelSystem::LevelSystem(ECS_Manager* manager) : ecsManager(manager) {
    // Charger la texture du Slime
    if (!slimeTexture.loadFromFile(AnimationData::getSlimeSpritePath())) {
        std::cerr << "Erreur: Impossible de charger la texture du Slime dans LevelSystem" << std::endl;
    }
}

LevelSystem::~LevelSystem() {
    clearLevel();
}

void LevelSystem::loadLevel(int levelNumber) {
    clearLevel();

    switch (levelNumber) {
        case 1:
            // Plateformes principales
            addPlatform({600.f, 650.f}, {400.f, 30.f}); // Plateforme de départ
            addPlatform({200.f, 550.f}, {200.f, 30.f}); // Plateforme gauche
            addPlatform({1000.f, 550.f}, {200.f, 30.f}); // Plateforme droite
            addPlatform({600.f, 450.f}, {200.f, 30.f}); // Plateforme centrale
            
            // Ennemis
            addEnemy({300.f, 500.f}, "BlueSlime");
            addEnemy({900.f, 500.f}, "BlueSlime");
            break;

        // Autres niveaux à ajouter ici
        default:
            break;
    }

    // Créer les entités à partir des données
    std::cout << "\n=== Création des plateformes ===" << std::endl;
    for (const auto& data : platformsData) {
        createPlatform(data);
    }

    std::cout << "\n=== Création des ennemis ===" << std::endl;
    for (const auto& data : enemiesData) {
        createEnemy(data);
    }
}

void LevelSystem::clearLevel() {
    // Vider les listes d'entités
    platforms.clear();
    enemies.clear();

    // Vider les données
    platformsData.clear();
    enemiesData.clear();
}

void LevelSystem::update() {
    // Mise à jour des animations des ennemis
    auto timerSystem = ecsManager->getSystem<TimerSystem>();
    if (!timerSystem) return;

    float deltaTime = timerSystem->DeltaTime();

    for (auto enemy : enemies) {
        auto sprite = ecsManager->getComponent<SpriteComponent>(enemy);
        if (sprite) {
            sprite->update(deltaTime);
        }
    }
}

void LevelSystem::draw(sf::RenderWindow& window) {
    // Dessiner les plateformes
    for (auto platform : platforms) {
        auto transform = ecsManager->getComponent<Transform>(platform);
        auto collider = ecsManager->getComponent<ColliderComponent>(platform);
        
        if (transform && collider) {
            // Dessiner la plateforme
            sf::RectangleShape platformShape;
            platformShape.setSize(collider->getSize());
            platformShape.setPosition(transform->getPosition());
            platformShape.setFillColor(sf::Color(100, 100, 100));
            window.draw(platformShape);

            // Dessiner le collider (pour le debug)
            sf::RectangleShape colliderShape;
            const sf::FloatRect& bounds = collider->getBoundingBox();
            colliderShape.setPosition(sf::Vector2f(bounds.position.x, bounds.position.y));
            colliderShape.setSize(sf::Vector2f(bounds.size.x, bounds.size.y));
            colliderShape.setFillColor(sf::Color::Transparent);
            colliderShape.setOutlineColor(sf::Color::Blue);
            colliderShape.setOutlineThickness(1.f);
            window.draw(colliderShape);
        }
    }

    // Dessiner les ennemis
    for (auto enemy : enemies) {
        auto transform = ecsManager->getComponent<Transform>(enemy);
        auto sprite = ecsManager->getComponent<SpriteComponent>(enemy);
        auto collider = ecsManager->getComponent<ColliderComponent>(enemy);
        
        if (transform && sprite) {
            window.draw(sprite->getSprite());
        }
        
        // Dessiner le collider des ennemis (pour le debug)
        if (collider) {
            sf::RectangleShape colliderShape;
            const sf::FloatRect& bounds = collider->getBoundingBox();
            colliderShape.setPosition(sf::Vector2f(bounds.position.x, bounds.position.y));
            colliderShape.setSize(sf::Vector2f(bounds.size.x, bounds.size.y));
            colliderShape.setFillColor(sf::Color::Transparent);
            colliderShape.setOutlineColor(sf::Color::Red);
            colliderShape.setOutlineThickness(1.f);
            window.draw(colliderShape);
        }
    }
}

void LevelSystem::addPlatform(const sf::Vector2f& position, const sf::Vector2f& size, const sf::Color& color) {
    PlatformData data;
    data.position = position;
    data.size = size;
    data.color = color;
    platformsData.push_back(data);
}

void LevelSystem::addEnemy(const sf::Vector2f& position, const std::string& type) {
    EnemyData data;
    data.position = position;
    data.type = type;
    enemiesData.push_back(data);
}

void LevelSystem::createPlatform(const PlatformData& data) {
    Entity* platform = ecsManager->createEntity("PlayerPlatform"); // Important: utiliser le même nom que dans PlayerScript
    
    // Ajouter le composant de transformation
    auto transform = ecsManager->addComponent<Transform>(platform);
    transform->setPosition(data.position.x, data.position.y);

    // Ajouter le collider
    auto collider = ecsManager->addComponent<ColliderComponent>(platform);
    collider->setPosition(data.position.x, data.position.y);
    collider->setSize(data.size.x, data.size.y);
    collider->setBoundingBox(sf::FloatRect(data.position, data.size));

    std::cout << "Platform created at: " << data.position.x << ", " << data.position.y 
              << " with size: " << data.size.x << "x" << data.size.y << std::endl;

    platforms.push_back(platform);
}

void LevelSystem::createEnemy(const EnemyData& data) {
    Entity* enemy = ecsManager->createEntity(data.type);
    
    // Ajouter le composant de transformation
    auto transform = ecsManager->addComponent<Transform>(enemy);
    transform->setPosition(data.position.x, data.position.y);

    // Ajouter les composants spécifiques selon le type
    if (data.type == "BlueSlime") {
        // Ajouter le sprite component
        auto spriteComp = ecsManager->addComponent<SpriteComponent>(enemy);
        spriteComp->setTexture(slimeTexture);
        spriteComp->setPosition(data.position.x, data.position.y);

        // Ajouter l'animation
        std::vector<sf::IntRect> idleFrames = AnimationData::getSlimeIdleFrames();
        auto slimeAnimation = ecsManager->addComponent<AnimationComponent>(enemy, idleFrames, 0.1f);
        spriteComp->setAnimation(std::shared_ptr<AnimationComponent>(slimeAnimation, [](AnimationComponent*) {}));

        // Ajouter le script du Slime
        auto slimeScript = ecsManager->addScript<BlueSlimeScript>(enemy);
        
        // Ajouter le collider
        auto collider = ecsManager->addComponent<ColliderComponent>(enemy);
        collider->setPosition(data.position.x, data.position.y);
        collider->setSize(32.f, 32.f);
        
        std::cout << "BlueSlime créé à la position: " << data.position.x << ", " << data.position.y << std::endl;
    }

    enemies.push_back(enemy);
} 