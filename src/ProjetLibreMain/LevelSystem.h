#pragma once
#include "ECS_Manager.h"
#include <SFML/Graphics.hpp>
#include <vector>

struct PlatformData {
    sf::Vector2f position;
    sf::Vector2f size;
    sf::Color color;
};

struct EnemyData {
    sf::Vector2f position;
    std::string type;
};

class LevelSystem {
private:
    ECS_Manager* ecsManager;
    std::vector<Entity*> platforms;
    std::vector<Entity*> enemies;
    std::vector<PlatformData> platformsData;
    std::vector<EnemyData> enemiesData;
    sf::Texture slimeTexture;

    void createPlatform(const PlatformData& data);
    void createEnemy(const EnemyData& data);

public:
    LevelSystem(ECS_Manager* manager);
    ~LevelSystem();

    void loadLevel(int levelNumber);
    void clearLevel();
    void update();
    void draw(sf::RenderWindow& window);

    // Méthodes d'ajout d'éléments
    void addPlatform(const sf::Vector2f& position, const sf::Vector2f& size, const sf::Color& color = sf::Color(100, 100, 100));
    void addEnemy(const sf::Vector2f& position, const std::string& type);

    // Getters
    const std::vector<Entity*>& getPlatforms() const { return platforms; }
    const std::vector<Entity*>& getEnemies() const { return enemies; }
}; 