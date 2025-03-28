#ifndef WEAPON_H
#define WEAPON_H

#include "Item.h"

class Weapon: public Item {
    private:
        int power; //power level of weapon
    public:
        Weapon(const std:: string& description, int powerlvl);

        ~Weapon();

        void use(Player* target) override;

        int getPower() const; // getter for power level

};

#endif