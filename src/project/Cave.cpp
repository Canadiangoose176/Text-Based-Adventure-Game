#include "Cave.h"

Cave::Cave () : Environment() {}

Cave::Cave(std::string description) {
    this->description = description;
}

Cave::Cave(std::string description, Item item) {
    
    this->description = description;
    containedItem = item;
}

Cave::Cave(std::string description, Item item, NPC* npc) {
    
    this->description = description;
    containedItem = item;
    containedNPC = npc;
}

Cave::~Cave() {}