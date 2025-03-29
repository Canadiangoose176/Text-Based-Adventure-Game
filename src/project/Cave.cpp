#include "Cave.h"
#include <iostream>

Cave::Cave(std::string description,
    std::string exploreDescription,
    Item* item,
    NPC* npc)
    : Environment(description, exploreDescription, item, npc) {}

Cave::~Cave() {}

void Cave::Enter() const {
    std::cout << std::endl << "You have entered a cave." << std::endl;
}

void Cave::Exit() const {
    std::cout << std::endl << "You have exited the cave." << std::endl;
}