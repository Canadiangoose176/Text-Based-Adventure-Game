#include "Weapon.h"

Weapon::Weapon(const std::string& description, int powerlvl)
             : Item(description), power(powerlvl) {}

Weapon::~Weapon() {}

int Weapon::getPower() const {
    return power;
}

void Weapon::use() {
    // do nothing
}