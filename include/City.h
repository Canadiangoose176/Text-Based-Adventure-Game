#ifndef CITY_H
#define CITY_H

#include "Action.h"
#include "Item.h"
#include "NPC.h"

#include <string>
#include <vector>

class City : public Environment {
    private:
    
    public:
        City();
        City(std::string description);
        City(std::string description, Item item);
        City(std::string description, Item item, NPC* npc);

        ~City();

        void Enter() const override;
        void Exit() const override;

};

#endif