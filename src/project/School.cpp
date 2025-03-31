#include "School.h"
#include "Player.h"
#include <iostream>


School::School(std::string description,
    std::string exploreDescription,
    Item* item,
    NPC* npc,
    Player* player)
    : Environment(description, exploreDescription, item, npc),
      player(player){};

School::~School() {}

void School::Enter() {
    std::cout << std::endl << "You have entered a School." << std::endl;
}

void School::Exit() {
    std::cout << std::endl << "You have exited the School." << std::endl;
}

void School::s1Method(){
    std::cout << std::endl << "The smog of the School has made you start coughing" << std::endl;

}


void School::s2Method(){
    std::cout << std::endl << "The cities toxic rain starts pouring it burns your skin, you have taken 5 damage." << std::endl;
    player->setHealth(player->getHealth()-5);
}