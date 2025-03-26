// Minimal source file that allows the pipeline to pass.

#include <iostream>
#include "Game.h"
#include "Cave.h"
#include "Weapon.h"

int main() {
    std::cout << "Hello, World!" << std::endl;

    Cave* cave = new Cave("A dark cave", "A dark cave with a faint light at the end", {}, nullptr, nullptr);
    Player* player = new Player(cave, 100);
    std::vector<Environment*> environments = {cave};
    std::vector<NPC*> npcs = {};
    Game* game = new Game(player, environments, npcs);
    Weapon* sword = new Weapon("A shiny sword", 5);
    game->player->getInventory()->addItem(sword);
    std::cout << player->getInventory()->size() << std::endl;
    return 0;
}
