#include "pch.h"
#include "InterfaceSystem.h"
#include <sstream>

InterfaceSystem::InterfaceSystem(sf::Font& font) : font(font), showStatsWindow(false), 
    statsText(nullptr), levelText(nullptr), expText(nullptr), healthText(nullptr),
    attackText(nullptr), defenseText(nullptr), playerStatsSprite(nullptr),
    currentFrame(0), frameTimer(0.0f), frameDuration(0.1f) {
    init();
}

InterfaceSystem::~InterfaceSystem() {
    delete statsText;
    delete levelText;
    delete expText;
    delete healthText;
    delete attackText;
    delete defenseText;
    delete playerStatsSprite;
}

void InterfaceSystem::init() {
    initStatsWindow();
    initHealthCircle();
}

void InterfaceSystem::initStatsWindow() {
    // Initialisation de la fenêtre de statistiques
    statsBackground.setSize({400, 500});
    statsBackground.setPosition({400, 110});
    statsBackground.setFillColor(sf::Color{0, 0, 0, 230});
    statsBackground.setOutlineColor(sf::Color::White);
    statsBackground.setOutlineThickness(2);

    expBarBackground.setSize({300, 20});
    expBarBackground.setPosition({450, 350});
    expBarBackground.setFillColor(sf::Color{50, 50, 50});

    expBarFill.setSize({0, 20});
    expBarFill.setPosition({450, 350});
    expBarFill.setFillColor(sf::Color{0, 255, 0});

    // Initialisation des textes
    levelText = new sf::Text(font);
    levelText->setString("Niveau: 1");
    levelText->setCharacterSize(24);
    levelText->setFillColor(sf::Color::White);
    levelText->setPosition({450, 300});

    expText = new sf::Text(font);
    expText->setString("Experience: 0/100");
    expText->setCharacterSize(18);
    expText->setFillColor(sf::Color::White);
    expText->setPosition({450, 380});

    healthText = new sf::Text(font);
    healthText->setString("HP: 100/100");
    healthText->setCharacterSize(18);
    healthText->setFillColor(sf::Color::White);
    healthText->setPosition({450, 420});

    attackText = new sf::Text(font);
    attackText->setString("Att: 10");
    attackText->setCharacterSize(18);
    attackText->setFillColor(sf::Color::White);
    attackText->setPosition({450, 450});

    defenseText = new sf::Text(font);
    defenseText->setString("Def: 5");
    defenseText->setCharacterSize(18);
    defenseText->setFillColor(sf::Color::White);
    defenseText->setPosition({450, 480});
}

void InterfaceSystem::setPlayerStatsTexture(const sf::Texture& texture) {
    playerStatsTexture = texture;
    if (playerStatsSprite == nullptr) {
        playerStatsSprite = new sf::Sprite(playerStatsTexture);
        playerStatsSprite->setPosition({550, 150});
        playerStatsSprite->setScale({2.0f, 2.0f});
    } else {
        playerStatsSprite->setTexture(playerStatsTexture);
    }
}

void InterfaceSystem::initHealthCircle() {
    // Initialisation de l'indicateur de vie circulaire
    healthCircleRadius = 30.0f;
    healthCirclePosition = sf::Vector2f{50.0f, 50.0f};
    
    healthCircle.setRadius(healthCircleRadius);
    healthCircle.setPosition(healthCirclePosition);
    healthCircle.setFillColor(sf::Color::Red);
    healthCircle.setOrigin({healthCircleRadius, healthCircleRadius});
    
    healthCircleBackground.setRadius(healthCircleRadius);
    healthCircleBackground.setPosition(healthCirclePosition);
    healthCircleBackground.setFillColor(sf::Color{0, 0, 0, 128});
    healthCircleBackground.setOrigin({healthCircleRadius, healthCircleRadius});
}

void InterfaceSystem::updatePlayerAnimation(float deltaTime) {
    if (!idleFrames.empty() && playerStatsSprite) {
        frameTimer += deltaTime;
        if (frameTimer >= frameDuration) {
            frameTimer = 0.0f;
            currentFrame = (currentFrame + 1) % idleFrames.size();
            playerStatsSprite->setTextureRect(idleFrames[currentFrame]);
        }
    }
}

void InterfaceSystem::update(Life* lifeComponent, float deltaTime) {
    if (lifeComponent) {
        float healthPercent = static_cast<float>(lifeComponent->GetValue()) / lifeComponent->getMaxHealth();
        healthCircle.setScale({healthPercent, healthPercent});

        // Mise à jour des textes de statistiques
        if (showStatsWindow) {
            std::stringstream ss;
            
            ss << "Niveau: " << lifeComponent->getLevel();
            levelText->setString(ss.str());

            ss.str("");
            ss << "Exp: " << lifeComponent->getExperience() << "/" << lifeComponent->getExperienceToNextLevel();
            expText->setString(ss.str());

            float expPercentage = static_cast<float>(lifeComponent->getExperience()) / lifeComponent->getExperienceToNextLevel();
            expBarFill.setSize({300 * expPercentage, 20});

            ss.str("");
            ss << "HP: " << lifeComponent->GetValue() << "/" << lifeComponent->getMaxHealth();
            healthText->setString(ss.str());

            ss.str("");
            ss << "Att: " << lifeComponent->getAttack();
            attackText->setString(ss.str());

            ss.str("");
            ss << "Def: " << lifeComponent->getDefense();
            defenseText->setString(ss.str());

            // Mettre à jour l'animation du sprite du joueur
            updatePlayerAnimation(deltaTime);
        }
    }
}

void InterfaceSystem::draw(sf::RenderWindow& window) {
    // Dessin de l'indicateur de vie
    window.draw(healthCircleBackground);
    window.draw(healthCircle);

    // Dessin de la fenêtre de statistiques si elle est visible
    if (showStatsWindow) {
        window.draw(statsBackground);
        window.draw(expBarBackground);
        window.draw(expBarFill);
        window.draw(*levelText);
        window.draw(*expText);
        window.draw(*healthText);
        window.draw(*attackText);
        window.draw(*defenseText);
        if (playerStatsSprite) {
            window.draw(*playerStatsSprite);
        }
    }
}

void InterfaceSystem::toggleStatsWindow() {
    showStatsWindow = !showStatsWindow;
} 