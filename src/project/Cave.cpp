#include "Cave.h"

Cave::Cave () : Environment() {}

Cave::Cave(std::string description) : Environment() {
    this->description = description;
}

Cave::Cave(std::string description, Item item) : Environment() {
    
    this->description = description;
    containedItem = item;
}

Cave::Cave(std::string description, Item item, NPC* npc) : Environment() {
    
    this->description = description;
    containedItem = item;
    containedNPC = npc;
}

Cave::~Cave() {}