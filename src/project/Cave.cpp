#include "Cave.h"
#include "Player.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Cave::Cave(std::string description,
    std::string exploreDescription,
    Item* item,
    NPC* npc,
    Player* player): Environment(description, exploreDescription, item, npc), player(player){};

Cave::~Cave() {}



void Cave::Enter() {
    std::cout << std::endl << "You have entered a cave." << std::endl;
    Cave::totalCollapse();
}

void Cave::Exit() {
    std::cout << std::endl << "You have exited the cave." << std::endl;
}

void Cave::totalCollapse() {
    std::srand(std::time(0));
    int randomNum = (std::rand() % 100) + 1; // Random number between 1 and 100
    if(randomNum >= 6 && randomNum <= 15){
        Cave::caveIn();
    }
    if(randomNum <= 5){
        player->setHealth(0);
        std::cout << std::endl << "Womp, womp the cave collapsed and you died. Unlucky :(" << std::endl;
    }
}

void Cave::caveIn() {
    std::cout << std::endl << "A stalactite has fallen on you, you have taken 10 damage." << std::endl;
    player->setHealth(player->getHealth()-10);
}

