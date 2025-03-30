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
        bool isRunning_; 
        
        // WORLD INITIALIZATION
        void initializeWorld();
        void initializeRoomActions();
        void cleanupRooms();
        void cleanupActions();

    public:

    Game();
    ~Game();
    
    // Game state control
    void startGame();
    void endGame(bool victory = false);
    bool isRunning() const { return isRunning_; }

    //World Interaction
    bool moveToNextRoom();
    Environment* getCurrentRoom() const;
    void displayCurrentRoom() const;
    void processInput(const std::string& input);

    //Player Management
    Player* getPlayer() const { return player; }

    void playGame(); // Main game loop

};

#endif