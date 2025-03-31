#include "Move.h"
#include "Player.h"
#include "Environment.h"
#include <string>

Move::Move(std::string desc, Player* p, Environment* NextEnv)
: Action(desc, p), nextEnvironment(NextEnv) {}

void Move::perform() {
    if (player && canPerform()) {  // Add null check for player
        if (player->getEnvironment()) {  // Check current environment exists
            player->getEnvironment()->Exit();
        }
        player->setEnvironment(nextEnvironment);
        if (nextEnvironment) {  // Check next environment exists
            nextEnvironment->Enter();
        }
    }
}

bool Move::canPerform() const {
    if (!player) return false;  // Can't perform without player
    if (!nextEnvironment) return false;  // Can't move to null environment
    
    // Check if current environment exists and allows movement
    Environment* currentEnv = player->getEnvironment();
    return currentEnv ? currentEnv->getCanMoveForward() : false;
}