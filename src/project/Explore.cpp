#include "Explore.h"
#include "Player.h"
#include <iostream>
#include <string>

// Constructor
Explore::Explore(Player* p, const std::string& exploreDescription)
    : Action("Explore", p), exploreDescription(exploreDescription) {}

void Explore::perform() {
    if (canPerform()) {
        std::cout << "You explore the area: " << exploreDescription << std::endl;
    } else {
        std::cout << "You cannot explore this area." << std::endl;
    }
}
bool Explore::canPerform() const {
    return true;
}
