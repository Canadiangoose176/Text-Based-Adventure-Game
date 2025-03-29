#include "Move.h"

Move::Move(Player* p,const std:: string&direction, Environment* NextEnv)
:Action(p), direction(direction),nextEnvironment(NextEnv){}

void Action::preform(){
    if (canPreform()){
        player->setEnvironment(nextEnvironment);
    }
}

bool Move::canPreform(){
    if(nextEnvironment != nullptr){
        return true;
    } else{
        return false;
    }
}