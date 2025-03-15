#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Environment.h"
#include "NPC.h"

#include <vector>

class Game {
private:
    //
public:
    // Constructors
    Game();
    Game(Player* player, 
        std::vector<Environment*> environments, 
        std::vector<NPC*> npcs);
    // Destructor
    ~Game();
    // Member functions
    void winGame();
    void loseGame();
    void quitGame();

    // Public attributes
    Player* player;
    std::vector<Environment*> environments;
    std::vector<NPC*> npcs;
};

#endif