#pragma once

#include "SystemInterface.h"
#include "ECS_Manager.h"
#include "CameraComponent.h"
#include "Transform.h"
#include <SFML/Graphics.hpp>

class CameraSystem : public ISystem {
private:
    ECS_Manager* ecsManager;
    sf::RenderWindow* window;

public:
    CameraSystem(ECS_Manager* manager, sf::RenderWindow* win);
    virtual ~CameraSystem();

    virtual void update() override;
};
