#include "NPC.h"

NPC::NPC() : description(""),message(""), friendly(true), strength(1) {} 

NPC::NPC(std::string description, std::string message, bool f, int s)
    : description(description),message(message), friendly(f), strength(s) {}

void NPC::setMessage(std::string msg) {
        message = msg;
    }

std::string NPC::getMessage() const {
    return message;
}

void NPC::setDescription(std::string desc) {
    description = desc;
}

std::string NPC::getDescription() const{
    return description;
}

void NPC::setFriendly(bool isFriendly) {
    friendly = isFriendly;
}

bool NPC::getFriendly() const{
    return friendly;
}

void NPC::setStrength(int s) {
    strength = s;
}
int NPC::getStrength() const {
    return strength;
}

