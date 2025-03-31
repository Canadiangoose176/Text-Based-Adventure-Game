#include "Forest.h"
#include "Player.h"
#include <iostream>


Forest::Forest(std::string description,
    std::string exploreDescription,
    Item* item,
    NPC* npc,
    Player* player)
    : Environment(description, exploreDescription, item, npc),
      player(player){};

Forest::~Forest() {}

void Forest::Enter() {
    std::cout << std::endl << "You have entered a Forest." << std::endl;
}

void Forest::Exit() {
    std::cout << std::endl << "You have exited the Forest." << std::endl;
}

void Forest::s1Method(){
    std::cout << std::endl << "The cities toxic rain starts pouring it burns your skin, you have taken 5 damage." << std::endl;
    player->setHealth(player->getHealth()-5);
}

void Forest::s2Method(){

    std::cout << "lol";
}