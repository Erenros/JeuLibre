//#pragma once
//#include "SystemInterface.h"
//#include "ECS_Manager.h"
//#include "Dialogue.h"
//#include "RenderSystem.h"
//#include <SFML/Graphics.hpp>
//#include <iostream>
//
//class DialogueSystem : public ISystem {
//private:
//    ECS_Manager* ecsManager;
//    RenderSystem* renderSystem;
//    sf::Font font;
//
//public:
//    DialogueSystem(ECS_Manager* manager, RenderSystem* rs)
//        : ecsManager(manager), renderSystem(rs)
//    {
//        if (!font.loadFromFile("arial.ttf")) {
//            std::cerr << "Erreur lors du chargement de la police arial.ttf" << std::endl;
//        }
//    }
//
//    virtual ~DialogueSystem() = default;
//
//    virtual void update() override {
//        sf::RenderWindow& window = renderSystem->getWindow();
//        window.clear();
//
//        const std::vector<Entity*>& entities = ecsManager->getAllEntities();
//        for (Entity* entity : entities) {
//            Dialogue* dialogue = ecsManager->getComponent<Dialogue>(entity);
//            if (dialogue) {
//                sf::Text text;
//                text.setFont(font);
//                text.setString(dialogue->getMessage());
//                text.setCharacterSize(24);
//                text.setFillColor(sf::Color::White);
//                text.setPosition(10.f, 10.f);
//                window.draw(text);
//            }
//        }
//        window.display();
//    }
//};
