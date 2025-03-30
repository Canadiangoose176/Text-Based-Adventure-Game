#include "Forest.h"
#include "Player.h"
#include <iostream>


Forest::Forest(std::string description,
    std::string exploreDescription,
    Item* item,
    NPC* npc,
    Player* player): Environment(description, exploreDescription, item, npc), player(player){};

Forest::~Forest() {}

void Forest::Enter() const {
    std::cout << std::endl << "You have entered a Forest." << std::endl;
}

void Forest::Exit() const {
    std::cout << std::endl << "You have exited the Forest." << std::endl;
}

