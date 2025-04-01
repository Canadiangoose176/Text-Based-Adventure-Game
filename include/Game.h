#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Environment.h"
#include "NPC.h"
#include "Action.h"


#include <vector>
#include <string>

class Game {
 public:
    Player* player;
    std::vector<Environment*> rooms; //linear sequence of rooms
    int currentRoomIndex;   //tracks position in vector

    // WORLD INITIALIZATION
    void initializeWorld();
    void initializeRoomActions();
    void cleanupRooms();
    void cleanupActions();

 public:
    Game();
    ~Game();

    //Player Management

    void playGame(); // Main game loop
};

#endif
