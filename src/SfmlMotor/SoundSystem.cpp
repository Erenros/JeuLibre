#include "pch.h"
#include "SoundSystem.h"
#include "SoundComponent.h"

SoundSystem::SoundSystem()
    : ecsManager(nullptr)
{
}

void SoundSystem::setECSManager(ECS_Manager* manager) {
    this->ecsManager = manager;
}

void SoundSystem::start() {
    if (!ecsManager)
        return;

    // Parcours de toutes les entités pour détecter celles possédant un SoundComponent
    const auto& allEntities = ecsManager->getAllEntities();
    for (Entity* entity : allEntities) {
        if (ecsManager->getComponent<SoundComponent>(entity)) {
            soundEntities.push_back(entity);
        }
    }
}

void SoundSystem::update() {
    // Exemple de mise à jour : vérifier l'état de lecture des sons et agir si besoin.
    for (Entity* entity : soundEntities) {
        SoundComponent* sndComp = ecsManager->getComponent<SoundComponent>(entity);
        if (sndComp) {
            // Par exemple, si le son n'est plus en lecture, on peut déclencher une action,
            // ou le remettre dans une file d'attente pour réactivation.
            // Ici, on laisse simplement un commentaire pour l'extension de cette logique.
            if (!sndComp->isPlaying()) {
                // Logique éventuelle pour un son qui a terminé sa lecture.
            }
        }
    }
}

void SoundSystem::addEntity(Entity* entity) {
    if (entity && ecsManager->getComponent<SoundComponent>(entity)) {
        soundEntities.push_back(entity);
    }
}