#include "pch.h"
#include "RenderSystem.h"
#include <iostream>

RenderSystem::RenderSystem()
    : m_graphicsEngine(nullptr)
{
}

void RenderSystem::Init(GraphicsEngine* graphics)
{
    m_graphicsEngine = graphics;
}

void RenderSystem::start()
{
    std::cout << "Render system starting..." << std::endl;
}

void RenderSystem::addEntity(Entity* entity)
{
    if (entity &&
        ecsManager->getComponent<ComponentRenderer>(entity) &&
        ecsManager->getComponent<ComponentTransform>(entity))
    {
        System::addEntity(entity);
    }
}

void RenderSystem::update()
{
    for (Entity* entity : entities)
    {
        RenderEntity(entity);
    }
}

void RenderSystem::RenderEntity(Entity* entity)
{
    auto transform = ecsManager->getComponent<ComponentTransform>(entity);
    auto renderer = ecsManager->getComponent<ComponentRenderer>(entity);

    if (transform && renderer && renderer->IsVisible())
    {
        Model* model = renderer->getModel();
        if (model)
        {
            // Mettre à jour la matrice de transformation du modèle
            model->transform.matrix = transform->GetWorldMatrix();
        }
    }
}