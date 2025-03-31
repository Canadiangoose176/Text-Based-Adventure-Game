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
    Environment* cave1 = new Cave("Dark cave", "You found an entrance to a larger opening in the cave and a small health potion", player);
    cave1->setContainedItem(new HealthPotion("Small Health Potion", 20));
    // Cave 2
    Environment* cave2 = new Cave("Bouldered cave", "You see a boulder covering the exit of the cave and see the number 40 etched into the cave wall beside a stone numberpad", player);
    // Cave 3
    Environment* cave3 = new Cave("Glimmering Cave", "You see sunlight ahead, find a health potion on the ground, but a massive stone golem blocks your exit", player);
    cave3->setContainedItem(new HealthPotion("Health Potion", 40));
    cave3->setContainedNPC(new NPC("A large Golem","To pass me you must solve this riddle : What has to be broken before you can use it?", true,1));
    // Forest 1
    Environment* forest1 = new Forest("Enchanted Forest", "As you venture deeper into the Enchanted Forest,you see a beautiful elf and uncover a gleaming bow", player);
    forest1->setContainedNPC(new NPC("Elf", "An elf warns, 'Beware, hostile creatures lurk ahead", true, 1));
    forest1->setContainedItem(new Weapon("Elf Bow", 3));
    // Foresst 2
    Environment* forest2 = new Forest("Moonlit Clearing", "Wolves emerge from the shadows, snarling, standing between you and the path ahead", player);
    forest2->setContainedNPC(new NPC("Pack of Wolves", "WOOF WOOF", false, 2));
    // Forest 3
    Environment* forest3 = new Forest("Twinklebrook Grove", "Fairies dance between the trees, their glowing wings shimmering in the moonlight.", player);
    forest3->setContainedNPC(new NPC("Fairy", "he fairy tells you, 'Explore ahead to find a sword before you face the beast", true, 1));
    forest3->setContainedItem(new Weapon("Rusty Longsword",11));
    // Forest 4
    Environment* forest4 = new Forest("Shrouded Thicket", "Defeat the Leaf Beast to pass and find a torn, important clue", player);
    forest4->setContainedNPC(new NPC("The Leafbeast", "RAHHHH", false, 10));
    forest4->setContainedItem(new Clue("A ripped peice of paper with the password to what seems to be a house code","529.."));
    // City 1
    Environment* city1 = new City("Ironwood Border", "You find a ripped note with what seems to be a house code", player);
    city1->setContainedItem(new Clue("This seems to be the other half of the note you picked up","..384"));
    // City 2
    Environment* city2 = new City("Flicker Alley", "You spot a familiar face in the shadows and they approach you. You also find what seems to be a health potion", player);
    city2->setContainedNPC(new NPC("????","Remember to explore again if you forgot anything, and don't drink anything around here.", true,1));
    city2->setContainedItem(new DiePotion("It looks like a health potion?"));
    // City 3
    Environment* city3 = new City("Your House??", "As you walk up the stairs to your front door you see a keypad", player);
    // SCHOOL
    Environment* school1 = new School("With a loud bang, the teachers voice snapped him awake,", "You groggily move your head around but then your teacher yells at you", player);
    school1->setContainedNPC(new NPC("Teacher", "Your teacher says Jachin what's 10*12?", true, 10)); //cl
    // FINAL ROOM - GROUNDHOG DAY
    Environment* cave4 = new Cave("You awake in the same dark ominous cave", "A sinking feeling fills you as the harsh reality sets in—you never actually left.", player);
    cave4->setContainedItem(new Clue("A peice of paper from a childs schoolbook", "YOU WON THE GAME"));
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
    rooms[1]->addAction(new Help(player, "Really couldnt figure this one out? The solution is 40"));
    //Cave 3 talk to npc to solve riddle
    rooms[2]->setCanMoveForward(false);
    rooms[2]->addAction(new Interact("Would you like to try the riddle?",player,"stone"));
    rooms[2]->addAction(new Help(player, "The answer to the riddle is stone"));
    //Forest 2 to must fight wolves to pass through
    rooms[4]->setCanMoveForward(false);
    // Forest 4 defeat leaf beast 
    rooms[6]->setCanMoveForward(false);
    //House before being woken up
    rooms[9]->setCanMoveForward(false);
    rooms[9]->addAction(new Interact("Door Keypad",player,"529384"));
    rooms[9]->addAction(new Help(player, "The code is 529384, "
        "you should have two notes each containing half the code. "
        "Find them in your inventory."));
    //School
    rooms[10]->setCanMoveForward(false);
    rooms[10]->addAction(new Interact("Teacher",player,"120"));
    rooms[10]->addAction(new Help(player, "Talk to the teacher and enter the "
                                        "solution to the math problem"));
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
        std::cout << "\nCurrentHP: " << player->getHealth() << std::endl;
        if(player->getHealth() <= 0) {
            std::cout << "==========================" << std::endl;
            std::cout << "You have died. Game over." << std::endl;
            std::cout << "==========================" << std::endl;
            break; // Exit the game loop if player is dead
        }
        std::cout << "Current room: " << player->getEnvironment()->getDescription() << std::endl;
        // Display available actions
        player->getEnvironment()->displayAvailableActions();

        // Get user input
        int selection;
        std::cout << "Select an action (or 99 to quit): ";
        
        // Check if input is valid
        if (!(std::cin >> selection)) {
            // Clear the error state
            std::cin.clear();
            // Ignore the rest of the line
            while (std::cin.get() != '\n');
            std::cout << "\nInvalid input. Please enter a number." << std::endl;
            continue;
        }
        std::cout << std::endl;
        if (selection == 99) {
            break; // Exit the game
        } else if (selection >= 0 && selection < int(player->getEnvironment()->getActions().size())) {
            player->getEnvironment()->getActions()[selection]->perform(); // perform the action selected by the user
        } else {
            std::cout << "Invalid selection. Try again." << std::endl;
        }
    }
}