#include "Move.h"
#include "Player.h"
#include "Environment.h"
#include <string>

Move::Move(std::string desc, Player* p, Environment* NextEnv)
: Action(desc, p), nextEnvironment(NextEnv) {}

void Move::perform(){
    if (canPerform()){
        player->getEnvironment()->Exit(); // Exit the current environment
        player->setEnvironment(nextEnvironment);
        player->getEnvironment()->Enter(); // Enter the new environment
    }
}



bool Move::canPerform() const{
    bool canMove = player->getEnvironment()->getCanMoveForward();
    return canMove && nextEnvironment != nullptr;
}
