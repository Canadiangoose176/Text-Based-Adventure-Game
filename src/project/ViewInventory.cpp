#include "ViewInventory.h"
#include "Player.h"
#include <iostream>

//contructor
ViewInventory::ViewInventory(Player* p)
        : Action("view inventory", p){}

void ViewInventory::perform() {
    //Add logic to display player's inventory

}

bool ViewInventory::canPerform() const{
    // player can always view inventory
    return true;
}