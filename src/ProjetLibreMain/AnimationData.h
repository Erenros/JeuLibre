#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

namespace AnimationData {

    inline std::string getSlimeSpritePath() {
        return "../../res/ProjetLibreMain/BlueSlimeSpriteSheet.png";
    }

    inline std::string getBlackWizardSpritePath() {
        return "../../res/ProjetLibreMain/BlackWizardSpriteSheet.png";
    }

    inline std::string getLevelSprite() {
        return "../../res/ProjetLibreMain/TestLv.png";
    }


    // Slime Idle Animation (12 frames)
    inline std::vector<sf::IntRect> getSlimeIdleFrames() {
        std::vector<sf::IntRect> frames;
        frames.push_back(sf::IntRect({ 278, 92 }, { 65, 46 })); // Cadre 2 
        frames.push_back(sf::IntRect({ 398, 92 }, { 65, 46 })); // Cadre 3
        frames.push_back(sf::IntRect({ 514, 92 }, { 65, 46 })); // Cadre 4
        frames.push_back(sf::IntRect({ 629, 92 }, { 65, 46 })); // Cadre 5 
        frames.push_back(sf::IntRect({ 746, 92 }, { 65, 46 })); // Cadre 6
        frames.push_back(sf::IntRect({ 859, 92 }, { 65, 46 })); // Cadre 7
        frames.push_back(sf::IntRect({ 974, 92 }, { 65, 46 })); // Cadre 8
        frames.push_back(sf::IntRect({ 859, 92 }, { 65, 46 })); // Cadre 7
        frames.push_back(sf::IntRect({ 746, 92 }, { 65, 46 })); // Cadre 6
        frames.push_back(sf::IntRect({ 629, 92 }, { 65, 46 })); // Cadre 5 
        frames.push_back(sf::IntRect({ 514, 92 }, { 65, 46 })); // Cadre 4
        frames.push_back(sf::IntRect({ 398, 92 }, { 65, 46 })); // Cadre 3
        return frames;
    }

    // Black Wizard Idle Animation (8 frames)
    inline std::vector<sf::IntRect> getBlackWizardIdleFrames() {
        std::vector<sf::IntRect> frames;
        frames.push_back(sf::IntRect({ 150, 42 }, { 70, 82 })); // Cadre 1 
        frames.push_back(sf::IntRect({ 265, 42 }, { 70, 82 })); // Cadre 2 
        frames.push_back(sf::IntRect({ 380, 42 }, { 70, 82 })); // Cadre 3
        frames.push_back(sf::IntRect({ 495, 42 }, { 70, 82 })); // Cadre 4
        frames.push_back(sf::IntRect({ 609, 42 }, { 70, 82 })); // Cadre 5 
        frames.push_back(sf::IntRect({ 724, 42 }, { 70, 82 })); // Cadre 6
        frames.push_back(sf::IntRect({ 839, 42 }, { 70, 82 })); // Cadre 7
        frames.push_back(sf::IntRect({ 955, 42 }, { 70, 82 })); // Cadre 8
        return frames;
    }

    // Black Wizard Walk Animation (7 frames)
    inline std::vector<sf::IntRect> getBlackWizardWalkFrames() {
        std::vector<sf::IntRect> frames;
        frames.push_back(sf::IntRect({ 167, 182 }, { 66, 82 })); // Cadre 1 
        frames.push_back(sf::IntRect({ 282, 182 }, { 66, 82 })); // Cadre 2 
        frames.push_back(sf::IntRect({ 397, 182 }, { 66, 82 })); // Cadre 3
        frames.push_back(sf::IntRect({ 512, 182 }, { 66, 82 })); // Cadre 4
        frames.push_back(sf::IntRect({ 626, 182 }, { 66, 82 })); // Cadre 5 
        frames.push_back(sf::IntRect({ 741, 182 }, { 66, 82 })); // Cadre 6
        frames.push_back(sf::IntRect({ 856, 182 }, { 66, 82 })); // Cadre 7
        return frames;
    }

    // Black Wizard Jump Animation (18 frames)
    inline std::vector<sf::IntRect> getBlackWizardJumpFrames() {
        std::vector<sf::IntRect> frames;
        frames.push_back(sf::IntRect({ 151, 972 }, { 72, 90 })); // Cadre 1 
        frames.push_back(sf::IntRect({ 151, 972 }, { 72, 90 })); // Cadre 1 
        frames.push_back(sf::IntRect({ 266, 972 }, { 72, 90 })); // Cadre 2 
        frames.push_back(sf::IntRect({ 385, 972 }, { 72, 90 })); // Cadre 3
        frames.push_back(sf::IntRect({ 385, 972 }, { 72, 90 })); // Cadre 3
        frames.push_back(sf::IntRect({ 506, 957 }, { 72, 90 })); // Cadre 4
        frames.push_back(sf::IntRect({ 506, 957 }, { 72, 90 })); // Cadre 4
        frames.push_back(sf::IntRect({ 621, 950 }, { 72, 90 })); // Cadre 5
        frames.push_back(sf::IntRect({ 621, 950 }, { 72, 90 })); // Cadre 5
        frames.push_back(sf::IntRect({ 621, 950 }, { 72, 90 })); // Cadre 5
        frames.push_back(sf::IntRect({ 746, 965 }, { 83, 90 })); // Cadre 6
        frames.push_back(sf::IntRect({ 746, 965 }, { 83, 90 })); // Cadre 6
        frames.push_back(sf::IntRect({ 746, 965 }, { 83, 90 })); // Cadre 6
        frames.push_back(sf::IntRect({ 746, 965 }, { 83, 90 })); // Cadre 6
        frames.push_back(sf::IntRect({ 853, 970 }, { 75, 90 })); // Cadre 7
        frames.push_back(sf::IntRect({ 853, 970 }, { 75, 90 })); // Cadre 7
        frames.push_back(sf::IntRect({ 963, 970 }, { 75, 90 })); // Cadre 8
        frames.push_back(sf::IntRect({ 963, 970 }, { 75, 90 })); // Cadre 8
        return frames;
    }

    // Black Wizard Attack 1 Animation (7 frames)
    inline std::vector<sf::IntRect> getBlackWizardAttack1Frames() {
        std::vector<sf::IntRect> frames;
        frames.push_back(sf::IntRect({ 157, 402 }, { 114, 120 })); // Cadre 1 
        frames.push_back(sf::IntRect({ 272, 402 }, { 114, 120 })); // Cadre 2 
        frames.push_back(sf::IntRect({ 387, 402 }, { 114, 120 })); // Cadre 3
        frames.push_back(sf::IntRect({ 502, 402 }, { 114, 120 })); // Cadre 4
        frames.push_back(sf::IntRect({ 616, 402 }, { 114, 120 })); // Cadre 5 
        frames.push_back(sf::IntRect({ 731, 402 }, { 114, 120 })); // Cadre 6
        frames.push_back(sf::IntRect({ 846, 402 }, { 114, 120 })); // Cadre 7
        return frames;
    }
}
