#include <gtest/gtest.h>
#include "Explore.h"
#include "Player.h"

// Test fixture for Explore
class ExploreTest : public ::testing::Test {
protected:
    Player* player;
    Explore* exploreAction;

    void SetUp() override {
        player = new Player(); // Initialize a player
        exploreAction = new Explore(player, "You find an ancient ruin.");
    }

    void TearDown() override {
        delete exploreAction;
        delete player;
    }
};

// Test if the explore action is always performable
TEST_F(ExploreTest, CanAlwaysPerform) {
    EXPECT_TRUE(exploreAction->canPerform());
}

// Test the perform() method output
TEST_F(ExploreTest, PerformDisplaysCorrectMessage) {
    testing::internal::CaptureStdout(); // Capture console output
    exploreAction->perform();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("You explore the area: You find an ancient ruin."), std::string::npos);
}
