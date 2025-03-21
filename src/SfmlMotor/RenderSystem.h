#pragma once
#include "System.h"
#include "ComponentTransform.h"
#include "ComponentRenderer.h"
#include "GraphicsEngine.h"

// RenderSystem.h
class RenderSystem : public System {
private:
    GraphicsEngine* m_graphicsEngine;

public:
    RenderSystem();
    void Init(GraphicsEngine* graphics);
    void start() override;
    void update() override;
    void addEntity(Entity* entity) override;

private:
    void RenderEntity(Entity* entity);
};