#include "pch.h"
#include "WaitressDialogueScript.h"
#include <iostream>

WaitressDialogueScript::WaitressDialogueScript() 
    : isTalking(false), currentDialogueIndex(0) 
{
    dialogues.push_back("Bienvenue ! Comment puis-je vous aider ?");
    dialogues.push_back("Avez-vous décidé de ce que vous voulez ?");
    dialogues.push_back("Merci de votre visite ! À bientôt !");
}

void WaitressDialogueScript::update() {
    // Si la Waitress parle, afficher et avancer les dialogues
    if (isTalking) {
        showDialogue();
    }
}

void WaitressDialogueScript::showDialogue() {
    if (currentDialogueIndex < dialogues.size()) {
        std::cout << dialogues[currentDialogueIndex] << std::endl;  // Affiche le dialogue actuel
    }
}

void WaitressDialogueScript::advanceDialogue() {
    // Passer au dialogue suivant
    if (currentDialogueIndex < dialogues.size() - 1) {
        currentDialogueIndex++;
        showDialogue();  // Afficher le dialogue suivant
    } else {
        std::cout << "Fin des dialogues." << std::endl;
        isTalking = false;  // Arrêter la conversation
    }
}
