#include "ViewInventory.h"
#include "Player.h"
#include "Inventory.h"
#include <iostream>

//contructor
ViewInventory::ViewInventory(Player* p) : Action("view inventory", p){}

void ViewInventory::perform() {
    if(!player){
        std::cout << " No player available." <<std::endl;
        return;
    }

    Inventory* inventory = player->getInventory(); 

    const std::vector<Item*>& items = inventory->getItems(); //get list of items

    std::cout << "==== Inventory ====" << std:: endl;
    
    if (items.empty()) {
        std::cout << "Your inventory is empty." << std::endl;
    } else {
        int count = 0;
        for (Item* item : items) {
            std::cout << "- " << count << ": " << item->getDescription() <<std::endl; //display each item
            count++;
        }
    }
    std::cout << "================" <<std::endl;
    std::cout << "Select an item to use (or 99 to exit): " << std::endl;
    int selection;
    std::cin >> selection;
    if (selection >= 0 && selection < int(items.size())) {
        items[selection]->use(player); //use the selected item
    } else if (selection == 99) {
        std::cout << "Exiting inventory view." << std::endl;
    } else {
        std::cout << "Invalid selection." << std::endl;
    }
    std::cout << "================" <<std::endl;

}

bool ViewInventory::canPerform() const{
    // player can always view inventory
    return true;
}
