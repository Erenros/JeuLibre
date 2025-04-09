#include "pch.h"
#include "WaitressScript.h"
#include "WaitressDialogueScript.h"  // Inclure le script des dialogues pour interaction
#include "Transform.h"
#include "Rigidbody.h"
#include <cmath>  // Pour calculer la distance

WaitressScript::WaitressScript()
    : transform(nullptr), rigidbody(nullptr), movingRight(true), verticalSpeed(0.0f), onGround(true), isRunning(false), isTalking(false)
{
}

void WaitressScript::start() {
    transform = ecsManager->getComponent<Transform>(attachedEntity); // Récupérer le composant Transform
    rigidbody = ecsManager->addComponent<RigidBody>(attachedEntity); // Ajouter un composant Rigidbody
}

void WaitressScript::update() {
    move();  // Gérer le mouvement de la Waitress

    // Vérifier l'interaction avec le joueur (par exemple, quand le joueur est proche de la Waitress et appuie sur une touche)
    Vector2 waitressPosition = transform->getPosition();
    Vector2 playerPosition = playerTransform->getPosition();  // Supposons que tu as une référence à la position du joueur

    // Calculer la distance entre le joueur et la Waitress
    float distance = sqrt(pow(playerPosition.x - waitressPosition.x, 2) + pow(playerPosition.y - waitressPosition.y, 2));

    // Si le joueur est à moins de 5 unités de distance et appuie sur E, commencer le dialogue
    if (distance < 5.0f && sf::Keyboard::isKeyPressed(sf::Keyboard::E)) {
        isTalking = true;  // Commencer la conversation
        startDialogue();   // Démarrer les dialogues
    }

    // Appliquer la gravité et mettre à jour la position du personnage
    float gravity = -0.2f;
    Vector2 position = rigidbody->getPosition();

    if (!onGround) {
        Vector2 velocity = rigidbody->getVelocity();
        velocity.y += gravity;
        rigidbody->setVelocity(velocity);  // Appliquer la gravité
    }

    if (position.y + verticalSpeed <= 0.0f) {
        position.y = 0.0f;
        verticalSpeed = 0.0f;
        onGround = true;  // Le personnage est de nouveau au sol
    }
    else {
        position.y += verticalSpeed;  // Mettre à jour la position en Y
    }

    rigidbody->setPosition(position);  // Appliquer la position au Rigidbody
    transform->setPosition(position.x, position.y);  // Mettre à jour le Transform
}

void WaitressScript::move() {
    // Gérer le mouvement horizontal de la Waitress
    float moveSpeed = isRunning ? 1.0f : 0.5f;  // Vitesse plus rapide si la Waitress court, sinon plus lente
    Vector2 position = rigidbody->getPosition();

    if (movingRight) {
        position.x += moveSpeed;  // Déplacement vers la droite
    }
    else {
        position.x -= moveSpeed;  // Déplacement vers la gauche
    }

    rigidbody->setPosition(position);  // Appliquer la position au Rigidbody

    // Changer de direction si nécessaire (en fonction des limites définies)
    if (position.x > 50.0f) {
        movingRight = false;  // Si elle atteint une certaine limite, elle commence à aller à gauche
    }
    else if (position.x < -50.0f) {
        movingRight = true;  // Si elle atteint l'autre limite, elle commence à aller à droite
    }
}

void WaitressScript::startDialogue() {
    // Récupérer le script de dialogue de la Waitress
    WaitressDialogueScript* dialogueScript = ecsManager->getComponent<WaitressDialogueScript>(attachedEntity);
    if (dialogueScript) {
        dialogueScript->isTalking = true;  // Commencer le dialogue
        dialogueScript->showDialogue();   // Afficher le premier dialogue
    }
}
