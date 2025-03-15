#include "Game.h"

Game::Game(Player* p, 
          std::vector<Environment*> e, 
          std::vector<NPC*> n) {
    player = p;
    environments = e;
    npcs = n;
}