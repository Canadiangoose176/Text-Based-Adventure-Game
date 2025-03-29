/*#include "Game.h"
#include "Action.h"
#include "Cave.h"
#include "Help.h"
#include "Forest.h"
#include "ViewInventory.h"
#include "NPC.h"
#include "GrabItem.h"
#include "Environment.h"
#include "Talk.h"
#include <iostream>


Game::Game() : player(new Player()), currentRoomIndex(0) {
    
    initializeWorld(); // game creates a default player, initialize rooms
}

Game::~Game() {
    cleanupRooms();
    cleanupActions();
    delete player;
}

Game creates player, vector of rooms while Environement contains vector of actions
We also need to justify using Inheritance for Cave, City, Forest (they need to have Behaviour Difference/
unique data members/unique methods)

void Game::initializeWorld() {
    // Create rooms
    Environment* cave1 = new Cave("A dark cave", "The walls glisten with moisture");
    Environment* forest1 = new Forest("Enchanted forest", "Ancient trees whisper in the wind");
    rooms.push_back(cave1);
    rooms.push_back(forest1);

    // Add room contents
    cave1->setContainedItem(new Item("Torch"));
    forest1->setContainedNPC(new NPC("Elf"));

    rooms.push_back(cave1);
    rooms.push_back(forest1);
    initializeRoomActions();
}

void Game::initializeRoomActions() {
    for (Environment* room : rooms) {
        // Universal actions
        room->addAction(new Help(player));
        room->addAction(new ViewInventory(player));

        // Context-sensitive actions
        if (room->getContainedNPC()) {
            room->addAction(new Talk(player, room->getContainedNPC()));
        }
        if (room->getContainedItem()) {
            room->addAction(new GrabItem(player));
        }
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
    if (currentRoomIndex + 1 < rooms.size()) {
        currentRoomIndex++;
        return true;
    }
    return false;
}*/