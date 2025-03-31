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
    std::cout << std::endl << "You have entered your School" << std::endl;
    School::s1Method();
}

void School::Exit() {
    std::cout << std::endl << "You are not in the school anymore" << std::endl;
    s2Method();
}

void School::s1Method(){
    std::cout << std::endl << "You forgot your lunchkit, you have taken 5 damage" << std::endl;
    player->setHealth(player->getHealth() - 5);
}


void School::s2Method(){
    std::cout << std::endl << "Am I really still here? you ask" << std::endl;
}