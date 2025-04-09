#pragma once
#include "Script.h"
#include <string>
#include <vector>
#include <iostream>

class WaitressDialogueScript : public Script {
private:
    std::vector<std::string> dialogues;  // Liste des dialogues
    int currentDialogueIndex;  // Index du dialogue actuel
    bool isTalking;  // Indique si la waitress parle actuellement

public:
    WaitressDialogueScript();
    void start() override;
    void update() override;
    void showDialogue();  // Afficher un dialogue
    void advanceDialogue();  // Passer au dialogue suivant
};
