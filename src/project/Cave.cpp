#include "Cave.h"
#include "Player.h"
#include <iostream>

Cave::Cave(std::string description,
    std::string exploreDescription,
    Item* item,
    NPC* npc,
    Player* player): Environment(description, exploreDescription, item, npc){}
      Player*(player){};

Cave::~Cave() {}

void Cave::Enter() const {
    std::cout << std::endl << "You have entered a cave." << std::endl;
}

void Cave::Exit() const {
    std::cout << std::endl << "You have exited the cave." << std::endl;
}

void Cave::caveIn() {
    std::cout << std::endl << "A stalactite has fallen on you, you have taken 10 damage." << std::endl;
    if(player) {
        player->setHealth(player->getHealth()-10);
    }
}