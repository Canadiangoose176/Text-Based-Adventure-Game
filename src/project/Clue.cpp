#include "Clue.h"
#include "Player.h"
#include <iostream>


Clue::Clue(const std::string&cluename, const std::string&hint) : Item(cluename), hint(hint){}

Clue::~Clue() {}

//Read the clue
void Clue::use(Player* player){
    std::cout << getHint() << std::endl;
    if(player){ // add null check
    player->setHealth(player->getHealth());
    }
}

std::string Clue::getHint() const{
    return hint;
}
