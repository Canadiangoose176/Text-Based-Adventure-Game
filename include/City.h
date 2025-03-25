#ifndef CITY_H
#define CITY_H

#include "Environment.h"

#include <string>
#include <vector>

class City : public Environment {
    public:
    
    City(std::string description,
        std::string exploreDescription,
        std::vector<Action*> actions,
        Item* item,
        NPC* npc);
        
        ~City();

        void Enter() const override;
        void Exit() const override;

};

#endif