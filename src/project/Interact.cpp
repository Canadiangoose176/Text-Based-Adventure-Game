#include "Interact.h"
#include "Player.h"
#include <string>
#include <iostream>

Interact::Interact(std::string desc, Player* player, std::string solution)
 : Action(desc, player), solution(solution) {}

void Interact::perform() {
    if (canPerform()) {
        std::cout << "Enter the correct code to move forward: " << std::endl;
        std::string input;
        std::cin >> input;
        if (input == solution) {
            std::cout << "Correct code! You can move forward." << std::endl;
            player->getEnvironment()->setCanMoveForward(true);
        } else {
            std::cout << "Incorrect code. You feel a sharp pain in your head" << std::endl;
            player->setHealth(player->getHealth() - 5);
        }
    }
}

bool Interact::canPerform() const {
    return player->getEnvironment()->getCanMoveForward() == false;
}