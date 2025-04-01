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
    return 0;
}