#include "Game.h"
// Abstracts
#include "Action.h"
#include "Environment.h"
#include "Item.h"

// Actions
#include "Explore.h"
#include "Fight.h"
#include "GrabItem.h"
#include "Help.h"
#include "Interact.h"
#include "Move.h"
#include "Talk.h"
//#include "UseItem.h" -- not necessary. ViewInventory handles this
#include "ViewInventory.h"

// Concrete classes
#include "Cave.h"
#include "Forest.h"
#include "City.h"
#include "School.h"
#include "NPC.h"

// Concrete Items
#include "DiePotion.h"
#include "HealthPotion.h"
#include "Weapon.h"
#include "Clue.h"

#include <iostream>
#include <vector>
#include <string>


Game::Game() : player(new Player()), rooms({}), currentRoomIndex(0) {
    
    initializeWorld(); // game creates a default player, initialize rooms
}

Game::~Game() {
    cleanupRooms();
    cleanupActions();
    delete player;
}

// Game creates player, vector of rooms while Environement contains vector of actions
// We also need to justify using Inheritance for Cave, City, Forest (they need to have Behaviour Difference/
// unique data members/unique methods)

void Game::initializeWorld() {
    // Create rooms and Room Items. Room actions are added in the initializeRoomActions method
    // Cave 1
    Environment* cave1 = new Cave("Dark cave", "You found an entrance to a larger opening in the cave and a small health potion", nullptr, nullptr, player);
    cave1->setContainedItem(new HealthPotion("Small Health Potion", 20));
    // Cave 2
    Environment* cave2 = new Cave("Locked cave", "You find a locked door and see the number 40 etched into the cave wall", nullptr, nullptr, player);
    // Cave 3
    Environment* cave3 = new Cave("Glimmer Cave", "message that says you see sunlight , find health potion and a golem is in your way to leave", nullptr, nullptr, player);
    cave3->setContainedItem(new HealthPotion("Health Potion", 40));
    cave3->setContainedNPC(new NPC("A large Golem","To pass me you must solve this riddle : What has to be broken before you can use it?", true,1));

    // Forest 1
    Environment* forest1 = new Forest("Enchanted forest", "Message that helps you find a clue and weapon", nullptr, nullptr, player);
    forest1->setContainedNPC(new NPC("Elf", "elf warning about other hostile creatures up ahead", true, 1));
    forest1->setContainedItem(new Clue("A ripped peice of paper with the password to what seems to be a house code","529.."));
    forest1->setContainedItem(new Weapon("Elf Bow", 3));
    // Foresst 2
    Environment* forest2 = new Forest("Enchanted forest2", "Message that says wolfs stand in yor way", nullptr, nullptr, player);
    forest2->setContainedNPC(new NPC("Pack of Wolves", "woof", false, 2));
    // Forest 3
    Environment* forest3 = new Forest("Enchanted forest3", "Ancient trees whisper in the wind3", nullptr, nullptr, player);
    forest3->setContainedNPC(new NPC("Farmer", "Tells him to explore to find a sword before he fights ", true, 1));
    forest3->setContainedItem(new Weapon("Rsty Longsword",11));
    // Forest 4
    Environment* forest4 = new Forest("Forest4", "messag that says you must kill a leaf beast ", nullptr, nullptr, player);
    forest4->setContainedNPC(new NPC("The Leafbeat", "", false, 10)); //cl

    // City 1
    Environment* city1 = new City("CI1 - describe entrance to city", "describe finding the clue", nullptr, nullptr, player);
    city1->setContainedItem(new Clue("This seems to be the other half of the note you picked up","..384"));

    // City 2
    
    Environment* city2 = new City("CI2-describe a sketchy neighbourhood", "People hurry by, lost in their own worlds2", nullptr, nullptr, player);
    city2->setContainedNPC(new NPC("Describe someone that recognizes you ","reminder to go back and explore in case u missed clue and dont drink anything around here", true,1));
    city2->setContainedItem(new DiePotion("It looks like a health potion?"));

    // City 3

    Environment* city3 = new City("CI3- describe a inside of your room", "beside your bed there is a health potion", nullptr, nullptr, player);
    city3->setContainedItem(new HealthPotion("Small Health Potion", 20));
    // SCHOOL
    Environment* school1 = new School("S3 describe a kid who woke up i the middle of class", "You groggily move your head around but then your teacher yells at you", nullptr, nullptr, player);
    school1->setContainedNPC(new NPC("Teacher", "", false, 10)); //cl


    // FINAL ROOM - GROUNDHOG DAY
    Environment* cave4 = new Cave("S3 describe a kid who woke up i the middle of class", "You groggily move your head around but then your teacher yells at you", nullptr, nullptr, player);

    //Enviroment* city4 = new City("message FINAL ROOM _ WAKE UP ROOM", "message describes kids bedroom", nullptr, nullptr, player);
    rooms.push_back(cave1);
    rooms.push_back(cave2);
    rooms.push_back(cave3);
    rooms.push_back(forest1);
    rooms.push_back(forest2);
    rooms.push_back(forest3);
    rooms.push_back(forest4);
    rooms.push_back(city1);
    rooms.push_back(city2);
    rooms.push_back(city3);
    rooms.push_back(school1);
    rooms.push_back(cave4);
    
    
    player->setEnvironment(cave1); // Set initial environment for player
    initializeRoomActions();
}

void Game::initializeRoomActions() {
    int roomIndex = 0;
    for (Environment* room : rooms) {
        // Universal actions
        room->addAction(new Help(player, "Default help message"));
        room->addAction(new ViewInventory(player));
        room->addAction(new Explore(player, room->getExploreDescription()));

        // Context-sensitive actions
        if (room->getContainedNPC()) {
            NPC* npc = room->getContainedNPC();
            if(npc->getFriendly()){
                room->addAction(new Talk(player, npc));
            } else {
                room->addAction(new Fight("Attack the " + npc->getDescription(), player, npc));
            }
        }
        if (room->getContainedItem()) {
            room->addAction(new GrabItem(player, room->getContainedItem()));
        }
        if (roomIndex + 1 <= int(rooms.size())) { // Check if there is a next room
            room->addAction(new Move("Move Forward", player, rooms[roomIndex + 1]));
        }
        if (roomIndex - 1 >= 0) { // Check if there is a previous room
            room->addAction(new Move("Move Back", player, rooms[roomIndex - 1]));
        }
        roomIndex++;
    }

    // Specific room actions
    // Cave 2: Simple number puzzle -- solution is in explore description
    rooms[1]->setCanMoveForward(false);
    rooms[1]->addAction(new Interact("Enter a number to open the door", player, "40"));

    //Cave 3 talk to npc to solve riddle
    rooms[2]->setCanMoveForward(false);
    rooms[2]->addAction(new Interact("Would you like to try the riddle?",player,"stone"));
    //Forest 2 to must fight wolves to pass through
    rooms[4]->setCanMoveForward(false);
    // Forest 4 defeat leaf beast 
    rooms[6]->setCanMoveForward(false);
    //School 
    rooms[10]->setCanMoveForward(false);
    rooms[10]->addAction(new Interact("Jachin whats 10*12",player,"120"));
    //Cave again - want to make a trippy dream loop
    rooms[11]->setCanMoveForward(false);


}

void Game::cleanupRooms() {
    for (Environment* room : rooms) {
        room -> clearActions();
    }
}

void Game::cleanupActions() {
    for (Environment* room : rooms) {
        room -> clearActions();
    }
}

bool Game::moveToNextRoom() {
    if (currentRoomIndex + 1 < int(rooms.size())) {
        currentRoomIndex++;
        return true;
    }
    return false;
}

void Game::playGame(){
    std::cout << "Welcome to the game!" << std::endl;

    while (true) {
        std::cout << "CurrentHP: " << player->getHealth() << std::endl;
        std::cout << "Current room: " << player->getEnvironment()->getDescription() << std::endl;
        // Display available actions
        player->getEnvironment()->displayAvailableActions();

        // Get user input
        int selection;
        std::cout << "Select an action (or 99 to exit): ";
        
        // Check if input is valid
        if (!(std::cin >> selection)) {
            // Clear the error state
            std::cin.clear();
            // Ignore the rest of the line
            while (std::cin.get() != '\n');
            std::cout << "Invalid input. Please enter a number." << std::endl;
            continue;
        }

        if (selection == 99) {
            break; // Exit the game
        } else if (selection >= 0 && selection < int(player->getEnvironment()->getActions().size())) {
            player->getEnvironment()->getActions()[selection]->perform(); // perform the action selected by the user
        } else {
            std::cout << "Invalid selection. Try again." << std::endl;
        }
    }
}