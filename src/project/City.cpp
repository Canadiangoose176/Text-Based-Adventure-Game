#include "City.h"
#include "Player.h"
#include <iostream>
#include <chrono>
#include <ctime>
#include <thread>

City::City(std::string description,
    std::string exploreDescription,
    Item* item,
    NPC* npc,
    Player* player)
    : Environment(description, exploreDescription, item, npc),
      player(player) {};

City::~City() {}

void City::Enter() {
    std::cout << std::endl << "You have entered a City." << std::endl;
    City::s1Method();
    City::s2Method();
}

void City::Exit() {
    std::cout << std::endl << "You have exited the City." << std::endl;
    City::s1Method();
    City::s2Method();
}

void City::s1Method(){
    std::cout << std::endl << "The smog of the city has made you start coughing" << std::endl;
    int seconds = 30;
    while (seconds >= 1) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if(seconds % 5){
            std::cout << std::endl << "Cough cough cough." << std::endl;
        }
        seconds--;
    }
}

void City::s2Method(){
    std::cout << std::endl << "The cities toxic rain starts pouring it burns your skin, you have taken 5 damage." << std::endl;
    player->setHealth(player->getHealth()-10);
}
