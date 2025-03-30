#include "Move.h"
#include "Game.h"

#include "Player.h"
#include <string>

Move::Move(std::string desc, Player* p, Environment* NextEnv)
:Action(desc, p), nextEnvironment(NextEnv){}

void Move::perform(){
    if (canPerform()){
        player->getEnvironment()->Exit(); // Exit the current environment
        player->setEnvironment(nextEnvironment);
        player->getEnvironment()->Enter(); // Enter the new environment
    }
}

bool Move::canPerform() const{
    return nextEnvironment != nullptr;
}
