#ifndef HEALTHPOTION_H
#define HEALTHPOTION_H

#include "Item.h"
#include <string>

class HealthPotion : public Item {
    private:
        int healAmount; // amount of health restored by the potion
    public:
        HealthPotion(const std::string& description, int healAmount);

        ~HealthPotion() override;

        void use(Player* target) override;

};

#endif
