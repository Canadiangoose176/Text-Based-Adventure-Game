#ifndef GRABITEM_H
#define GRABITEM_H

#include "Action.h"
#include "Item.h"

class GrabItem : public Action {
    private:
        Item* item; //ptr to the item to grab
    
    public:
        GrabItem(Player* p, Item* item); // constructor
        ~GrabItem() override; //destructor
        void perform() override;
        bool canPerform() const override;
};

#endif