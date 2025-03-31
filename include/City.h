#ifndef CITY_H
#define CITY_H

#include "Environment.h"

#include <string>
#include <vector>

class City : public Environment {
    private:
        Player* player;
    public:
    
    City(std::string description,
        std::string exploreDescription,
        Item* item,
        NPC* npc,
        Player* player);

        ~City();
        //member functions
        void Enter() override;
        void Exit() override;
        //Unique member functions
        void s1Method() override;
        void s2Method() override;
};

#endif
