#include "City.h"
#include "Player.h"
#include <iostream>

City::City(std::string description,
    std::string exploreDescription,
    Item* item,
    NPC* npc)
    : Environment(description, exploreDescription, item, npc){};

City::~City() {}

void City::Enter() const {
    std::cout << std::endl << "You have entered a City." << std::endl;
}

void City::Exit() const {
    std::cout << std::endl << "You have exited the City." << std::endl;
}