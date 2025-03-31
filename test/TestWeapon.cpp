#include "Weapon.h"
#include "Player.h"
#include <gtest/gtest.h>
#include <memory>

class MockPlayer : public Player {
    public:
        MockPlayer() : Player(nullptr, 100), initialHealth(100) {}
        
        // Track initial health to calculate damage
        int initialHealth;
        
        int getDamageTaken() const {
            return initialHealth - getHealth();
        }
    };

class WeaponTest : public ::testing::Test {
protected:
    Weapon* sword;
    Weapon* axe;
    MockPlayer* player;

    void SetUp() override {
        sword = new Weapon("Sword", 10);
        axe = new Weapon("Battle Axe", 15);
        player = new MockPlayer();
    }

    void TearDown() override {
        delete sword;
        delete axe;
        delete player;
    }
};

/*TEST_F(WeaponTest, UseReducesPlayerHealth) {
    sword->use(player);
    EXPECT_EQ(player->getDamageTaken(), 5);  // Verify 5 damage
    EXPECT_EQ(player->getHealth(), 95);      // Verify health update
}


TEST_F(WeaponTest, DifferentWeaponsDealDifferentDamage) {
    sword->use(player);
    const int firstDamage = player->getDamageTaken();
    axe->use(player);
    EXPECT_EQ(player->getDamageTaken(), firstDamage + 5);  // 5 more damage
}

TEST_F(WeaponTest, ZeroPowerWeapon) {
    Weapon stick("Stick", 0);
    stick.use(player);
    EXPECT_EQ(player->getDamageTaken(), 5);  // Still 5 per Weapon.cpp
}*/

TEST_F(WeaponTest, IsInstanceOfItem) {
    EXPECT_TRUE(dynamic_cast<Item*>(sword) != nullptr);
}

TEST_F(WeaponTest, UseProducesCorrectOutput) {
    testing::internal::CaptureStdout();
    sword->use(player);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("-5HP"), std::string::npos);
}