#ifndef SCHOOL_H
#define SCHOOL_H

#include "Environment.h"
#include "Player.h"

#include <string>
#include <vector>

class School : public Environment {
    private:
    Player* player;
    public:
    
    School(std::string description,
        std::string exploreDescription,
        Item* item,
        NPC* npc,
        Player* player);
        
        ~School();

        void Enter() override;
        void Exit() override;
        //unique member functions 
        void s1Method() override;
        void s2Method() override;
        
};

#endif
