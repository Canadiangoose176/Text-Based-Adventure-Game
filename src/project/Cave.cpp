#include "Cave.h"
#include <iostream>

Cave::Cave(std::string description,
    std::string exploreDescription,
    std::vector<Action*> actions,
    Item* item,
    NPC* npc)
    : Environment(description, exploreDescription, actions, item, npc) {}

/*
    I think we dont need these and can just use the constructor above
    with empty values for things we dont need - Jachin
    
Cave::Cave(std::string description) {
    this->description = description;
}

Cave::Cave(std::string description, Item item) : Environment(description, , ) {}

Cave::Cave(std::string description, Item item, NPC* npc) {
    
    this->description = description;
    containedItem = item;
    containedNPC = npc;
}
*/
Cave::~Cave() {}

void Cave::Enter() const {
    std::cout << std::endl << "You have entered a cave." << std::endl;
}

void Cave::Exit() const {
    std::cout << std::endl << "You have exited the cave." << std::endl;
}