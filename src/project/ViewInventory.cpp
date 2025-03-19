#include "ViewInventory.h"
#include "Player.h"
#include "Inventory.h"
#include <iostream>

//contructor
ViewInventory::ViewInventory(Player* p) : Action("view inventory", p){}

void ViewInventory::perform() {
    cosnt Inventory& inventory = player-> getInventory(); 

    const std::vector<Item>& items = inventory.getItems(); //get list of items

    std::cout << "==== Inventory ====" <<std:: endl;
    
    if (items.empty()) {
        std::cout << "Your inventroy is empty." << std::endl;
    } else {
        for (const Item& item : items) {
            std::cout << "- " << item.getDescription() <<std::endl; //display each item
        }
    }
    std::cout << "================" <<std::endl;
}

bool ViewInventory::canPerform() const{
    // player can always view inventory
    return true;
}