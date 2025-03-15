#ifndef NPC_H
#define NPC_H

#include "Character.h"
#include <string>

class NPC : public Character {

    private:
        std::string message;
        std::string description;
    public:
        NPC(Environment* environment,
        const std:: string& msg,
        const std:: string& description,
        bool isFriendly);
    
    

}