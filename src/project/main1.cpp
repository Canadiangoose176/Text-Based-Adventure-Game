// Minimal source file that allows the pipeline to pass.

#include <iostream>
#include "Game.h"
#include "Cave.h"
#include "Weapon.h"
#include "Player.h"
#include "Item.h"

int main() {
    std::cout << "==== GAME START TEST ====" << std::endl;

    // TEST 1: environment creation
    std::cout << "\n Environment creation ..." <<std::endl;
    Cave* cave = new Cave("A dark cave", "A dark cave with a faint light at the end", {}, nullptr, nullptr);
    std:: cout << "Created cave: " << cave -> getDescription() << std::endl;
    
    // TEST 2: Plater creation
    std::cout << "\n Player creation...." << std::endl;
    Player* player = new Player(cave, 100);
    std::cout << "Player hp: " << player-> getHealth() << std:: endl;
    
    //TEST 3: Inventory system
    std::cout << "\n Inventory system...." << std::endl;
    Weapon* sword = new Weapon ("Steel Sword", 5);
    player-> getInventory()->addItem(sword);
    std::cout<< " Inventryy count: " << player-> getInventory()-> size() << std::endl;

    /*std::vector<Environment*> environments = {cave};
    std::vector<NPC*> npcs = {};
    
    Game* game = new Game(player, environments, npcs);
    Weapon* sword = new Weapon("A shiny sword", 5);
    game->player->getInventory()->addItem(sword);
    std::cout << player->getInventory()->size() << std::endl;*/
    
    return 0;
}
