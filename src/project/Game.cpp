#include "Game.h"
// Abstracts
#include "Action.h"
#include "Environment.h"

// Actions
#include "Explore.h"
#include "GrabItem.h"
#include "Help.h"
#include "Move.h"
#include "Talk.h"
#include "ViewInventory.h"

// Concrete classes
#include "Cave.h"
#include "Forest.h"
#include "City.h"
#include "NPC.h"

// Items
#include "Weapon.h"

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
    // Create rooms
    Environment* cave1 = new Cave("A dark cave", "The walls glisten with moisture", nullptr, nullptr, player);
    Environment* cave2 = new Cave("A dark cave2", "The walls glisten with moisture2", nullptr, nullptr, player);
    Environment* cave3 = new Cave("A dark cave3", "The walls glisten with moisture3", nullptr, nullptr, player);
    Environment* forest1 = new Forest("Enchanted forest", "Ancient trees whisper in the wind", nullptr, nullptr);
    Environment* forest2 = new Forest("Enchanted forest2", "Ancient trees whisper in the wind2", nullptr, nullptr);
    Environment* forest3 = new Forest("Enchanted forest3", "Ancient trees whisper in the wind3", nullptr, nullptr);
    Environment* city1 = new City("A bustling city", "People hurry by, lost in their own worlds", nullptr, nullptr);
    Environment* city2 = new City("A bustling city2", "People hurry by, lost in their own worlds2", nullptr, nullptr);
    Environment* city3 = new City("A bustling city3", "People hurry by, lost in their own worlds3", nullptr, nullptr);
    rooms.push_back(cave1);
    rooms.push_back(cave2);
    rooms.push_back(cave3);
    rooms.push_back(forest1);
    rooms.push_back(forest2);
    rooms.push_back(forest3);
    rooms.push_back(city1);
    rooms.push_back(city2);
    rooms.push_back(city3);

    // Add room contents
    cave1->setContainedItem(new Weapon("Stick", 1));
    forest1->setContainedNPC(new NPC("Elf", "An ancient being of the forest", true, 1));
    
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
            room->addAction(new Talk(player, room->getContainedNPC()));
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
    std::cout << "You are currently in: " << rooms[currentRoomIndex]->getDescription() << std::endl;
    std::cout << "Actions available:" << std::endl;

    while (true) {
        // Display available actions
        player->getEnvironment()->displayAvailableActions();

        // Get user input
        int selection;
        std::cout << "Select an action (or 99 to exit): ";
        std::cin >> selection;

        if (selection == 99) {
            break; // Exit the game
        } else if (selection > -1 && selection < int(player->getEnvironment()->getActions().size())) {
            player->getEnvironment()->getActions()[selection]->perform(); // perform the action selected by the user
        } else {
            std::cout << "Invalid selection. Try again." << std::endl;
        }
    }
}