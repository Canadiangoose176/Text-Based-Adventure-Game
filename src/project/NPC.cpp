#include "NPC.h"

NPC::NPC() : message(""),description(""), friendly(true) {} 

NPC::NPC(std::string message, std::string description, bool friendly)
    : message(message),description(description), friendly(friendly) {}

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

