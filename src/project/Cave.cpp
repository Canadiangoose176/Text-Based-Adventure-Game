#include "Cave.h"
#include "Player.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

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
    player->setHealth(player->getHealth()-10);
}

void Cave::totalCollapse() {
    std::srand(std::time(0));
    int randomNum = (std::rand() % 99);
    if(randomNum < 10){
        player->setHealth(0);
    }
    std::cout << std::endl << "Womp, womp the cave collapsed and you died. Unlucky :(" << std::endl;
}