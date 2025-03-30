// Minimal source file that allows the pipeline to pass.

#include <iostream>
#include "Game.h"
#include "Cave.h"
#include "Weapon.h"
#include "Player.h"
#include "Item.h"
#include "DiePotion.h"
#include "UseItem.h"

int main() {

    Game game; // create a game object
    game.playGame(); // start the game loop



    /* Commenting these out to test something else -- Jachin
    std::cout << "==== GAME START TEST ====" << std::endl;

    // TEST 1: environment creation
    std::cout << "\n Environment creation ..." <<std::endl;
    Cave* cave = new Cave("A dark cave", "A dark cave with a faint light at the end", nullptr, nullptr,nullptr);
    std:: cout << "Created cave: " << cave -> getDescription() << std::endl;
    
    // TEST 2: Player creation
    std::cout << "\n Player creation...." << std::endl;
    Player* player = new Player(cave, 100);
    std::cout << "Player hp: " << player-> getHealth() << std:: endl;
    
    //TEST 3: Inventory system
    std::cout << "\n Inventory system...." << std::endl;
    Weapon* sword = new Weapon ("Steel Sword", 5);
    player-> getInventory()->addItem(sword);
    std::cout<< " Inventryy count: " << player-> getInventory()-> size() << std::endl;

    //TEST 4: DiePotion use test
    std::cout << "\n TEST of DiePotion " << std::endl;
    DiePotion* poison = new DiePotion(" A bubbling black liquid that smells like death");

    std::cout << "\n adding poison tho inventory..." << std::endl;
    player->getInventory()->addItem(poison);

    //TEST NEW INVENTORY COUNT
    std::cout << "\n after adding POtion to inventory... \nInventory Count: " << 
        player-> getInventory() -> size() <<std::endl;

    //TEST: UseItem() on Potion
    std:: cout << "\n Testing UseItem Action ...." << std::endl;
    UseItem usePotion(player, poison); //create useItem action

    if (usePotion.canPerform()) {
        std::cout << "player HP before: " << player->getHealth() <<std::endl;
        usePotion.perform();
        std::cout << "Player HP after: " << player->getHealth() <<std::endl;
    }
    //TEST: UseItem() on Weapon
    std:: cout << "\n Using Weapon....." << std::endl;

    UseItem useSword(player, sword); // create another useitem 
    if (useSword.canPerform()) {
        useSword.perform(); 
    }

    delete player; 
    delete cave;
    */
    

    /*std::vector<Environment*> environments = {cave};
    std::vector<NPC*> npcs = {};
    
    Game* game = new Game(player, environments, npcs);
    Weapon* sword = new Weapon("A shiny sword", 5);
    game->player->getInventory()->addItem(sword);
    std::cout << player->getInventory()->size() << std::endl;
    */
    return 0;
}