#include "NPC.h"

NPC::NPC() : Character(), message(""),description(""), friendly(true) {} 

NPC::NPC(Environment* environment) : Character(), message(""), description(""), friendly(true) {
    setEnvironment(environment);
}

NPC::NPC(Environment* environment, std::string message, std::string description, bool friendly)
    : Character(), message(message),description(description), friendly(friendly) {
        setEnvironment(environment);
    }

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

