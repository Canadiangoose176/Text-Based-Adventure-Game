#ifndef VIEWINVENTORY_H
#define VIEWINVENTORY_H

#include "Action.h"
#include "Player.h"

class ViewInventory : public Action {
    public:

        ViewInventory(Player* p); //constructor

        void perform() override;  //perform the action (overrride)

        bool canPerform() const override;

};

#endif
