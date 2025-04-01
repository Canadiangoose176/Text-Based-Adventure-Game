#include "DiePotion.h"
#include "Player.h"
#include <string>
#include <iostream>
#include <gtest/gtest.h>
#include <memory>

class DieMockPlayer : public Player {
    public:
        explicit DieMockPlayer() : Player(nullptr, 100) {
        }
};

class TestDiePotion : public ::testing::Test {
    protected:
    DiePotion* diepot;
    DieMockPlayer* player;

    void SetUp() override {
        player = new DieMockPlayer();
        diepot = new DiePotion("Test msg");
    }

    void TearDown() override {
    }
};

TEST_F(TestDiePotion, TestDieMessage){
    EXPECT_EQ(diepot->getDescription(),"Test msg");
}

TEST_F(TestDiePotion, TestDieDeath){
    diepot->use(player);
    EXPECT_EQ(player->getHealth(), 0);
}