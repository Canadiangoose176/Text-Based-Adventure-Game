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
    std::cout << std::endl << "You wake up in a dark and damp cave" << std::endl;
    Cave::s1Method();
}

void Cave::Exit() {
    std::cout << std::endl << "You leave the cave with excitement" << std::endl;
    Cave::s1Method();
}

void Cave::s1Method() {
    std::srand(std::time(0));
    int randomNum = (std::rand() % 100) + 1; // Random number between 1 and 100
    std::cout<< randomNum << std::endl;
    if(randomNum > 50){
        Cave::s2Method();
    }
    if(randomNum <= 5){
        player->setHealth(0);
        std::cout << std::endl << "Womp, womp the cave collapsed and you died. Unlucky :(" << std::endl;
    }
}

void Cave::s2Method() {
    std::cout << std::endl << "A stalactite has fallen on you, you have taken damage." << std::endl;
    player->setHealth(player->getHealth()-10);
}
