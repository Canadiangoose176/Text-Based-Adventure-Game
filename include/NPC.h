#ifndef NPC_H
#define NPC_H

#include "Character.h"
#include <string>

class NPC : public Character {

    private:
        std::string message;
        std::string description;
        bool friendly;
    public:
        
        NPC(Environment* environment,
        const std:: string& msg,
        const std:: string& description,
        bool isFriendly); // constructor
    
        ~NPC();
        
        std::string getMessage() const;
        std::string getDescription() const;

        bool getFriendly() const;
};

#endif