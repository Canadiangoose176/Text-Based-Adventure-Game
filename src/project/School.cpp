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
