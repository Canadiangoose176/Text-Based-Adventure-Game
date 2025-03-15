#ifndef DIEPOTION_H
#define DIEPOTION_H

#include "Item.h"

class DiePotion : public Item {
    public:
        DiePotion(const std::string& description); //construct

        ~DiePotion() override;

        void use() override;
};

#endif