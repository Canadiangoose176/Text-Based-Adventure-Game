#include "NPC.h"

NPC::NPC() : description(""),message(""), friendly(true), strength(1) {} 

NPC::NPC(std::string description, std::string message, bool f, int s)
    : description(description),message(message), friendly(f), strength(s) {}

std::string NPC::getMessage() const {
    return message;
}

std::string NPC::getDescription() const{
    return description;
}

bool NPC::getFriendly() const{
    return friendly;
}

int NPC::getStrength() const {
    return strength;
}
