#include "Forest.h"
#include "Player.h"
#include <iostream>


Forest::Forest(std::string description,
    std::string exploreDescription,
    Player* player)
    : Environment(description, exploreDescription, nullptr, nullptr),
      player(player){};

Forest::~Forest() {}

void Forest::Enter() {
    std::cout << std::endl << "You enter the Enchanted Forest" << std::endl;
    s1Method();
}

void Forest::Exit() {
    std::cout << std::endl << "You leave Enchanted Forest" << std::endl;
    s2Method();
}

void Forest::s1Method(){
    std::cout << std::endl << "The Enchanted Forest rain has magically healed you" << std::endl;
    player->setHealth(player->getHealth()+10);
    if(player->getHealth() < 30){
        player->setHealth(50);
    }
}

void Forest::s2Method(){
    std::cout << "A magical mosquito bites you" <<std::endl;
    player->setHealth(player->getHealth()-1);
}