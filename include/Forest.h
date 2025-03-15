#ifndef FOREST_H
#define FOREST_H

#include "Action.h"
#include "Item.h"
#include "NPC.h"

#include <string>
#include <vector>

class Forest : public Environment {
    private:

    public:
        Forest();
        Forest(std::string description);
        Forest(std::string description, Item item);
        Forest(std::string description, Item item, NPC* npc);

        ~Forest();

        void Enter() const override;
        void Exit() const override;
};

#endif
