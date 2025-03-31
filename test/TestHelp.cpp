#include "Help.h"
#include "Player.h"
#include <gtest/gtest.h>
#include <memory>
#include <iostream>

class HelpTest : public ::testing::Test {
protected:
    Player* player;
    Help* helpAction;
    std::string testMessage = "Test help message";

    void SetUp() override {
        player = new Player(nullptr, 100);  // Initialize with 100 HP
        helpAction = new Help(player, testMessage);
    }

    void TearDown() override {
        delete helpAction;
        delete player;
    }
};

TEST_F(HelpTest, ConstructorInitializesCorrectly) {
    EXPECT_EQ(helpAction->getDescription(), "Get help");
    EXPECT_TRUE(helpAction->canPerform());
}

TEST_F(HelpTest, PerformOutputsCorrectMessage) {
    testing::internal::CaptureStdout();
    helpAction->perform();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find(testMessage), std::string::npos);
    EXPECT_NE(output.find("Help message..."), std::string::npos);
}

TEST_F(HelpTest, CanPerformAlwaysReturnsTrue) {
    // Test with healthy player
    EXPECT_TRUE(helpAction->canPerform());

    // Test with dead player
    player->setHealth(0);
    EXPECT_TRUE(helpAction->canPerform());

    // Test with null player (should handle gracefully)
    Help nullHelp(nullptr, "Null test");
    EXPECT_TRUE(nullHelp.canPerform());
}

TEST_F(HelpTest, PerformWithNullPlayerDoesNotCrash) {
    Help nullHelp(nullptr, "Null test");
    
    testing::internal::CaptureStdout();
    EXPECT_NO_THROW(nullHelp.perform());
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("Null test"), std::string::npos);
}

TEST_F(HelpTest, EmptyHelpMessageWorks) {
    Help emptyHelp(player, "");
    
    testing::internal::CaptureStdout();
    emptyHelp.perform();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Help message...") != std::string::npos);
    EXPECT_TRUE(output.find("\n") != std::string::npos);  // Expect at least newline
}