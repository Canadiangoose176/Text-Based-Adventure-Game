#include "DiePotion.h"
#include "Player.h"
#include <string>
#include <iostream>
#include <gtest/gtest.h>
#include <memory>

class DieMockPlayer : public Player {
    public:
        explicit DieMockPlayer() : Player(nullptr, 100) {
            healthWasSet = false;
            lastHealthValue = 100;
        }
        
        bool healthWasSet;
        int lastHealthValue;
        
        void setHealth(int newHP) override {
            lastHealthValue = newHP; 
            Player::setHealth(newHP);
            healthWasSet = true;
        }
};

class TestDiePotion : public ::testing::Test {}

