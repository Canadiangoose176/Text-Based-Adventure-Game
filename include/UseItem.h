#ifndef USEITEM_H
#define USEITEM_H

#include "Action.h"
#include "Item.h"

class UseItem : public Action {
    private:
        Item* item;

    public:
        UseItem(Player*p, Item* item);

        void perform() override;
        bool canPerform() const override;
    
};

#endif