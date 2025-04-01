#include <gtest/gtest.h>
#include "HealthPotion.h"
#include "Player.h"

// Test fixture for HealthPotion
class HealthPotionTest : public ::testing::Test {
protected:
    Player* player;
    HealthPotion* potion;

    void SetUp() override {
        player = new Player(); // Initialize player with default health (100)
        potion = new HealthPotion("Small Health Potion", 20);
    }

    void TearDown() override {
        delete potion;
        delete player;
    }
};

// Test potion increases health correctly
TEST_F(HealthPotionTest, PotionHealsPlayer) {
    player->setHealth(50); // Set health to 50
    potion->use(player);
    EXPECT_EQ(player->getHealth(), 70); // Health should increase by 20
}

TEST_F(HealthPotionTest, GetPotionName){
    EXPECT_EQ(potion->getDescription(),"Small Health Potion");
}