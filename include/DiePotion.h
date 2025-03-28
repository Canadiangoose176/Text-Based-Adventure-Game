#ifndef DIEPOTION_H
#define DIEPOTION_H

#include "Item.h"
#include <string>

class DiePotion : public Item {
    public:
        DiePotion(const std::string& description); //construct

        ~DiePotion() override;

        void use(Player* target) override;

};

#endif
