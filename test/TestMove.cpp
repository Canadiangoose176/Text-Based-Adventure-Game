#include "Move.h"
#include "Player.h"
#include "Environment.h"
#include <gtest/gtest.h>
#include <memory>

class MoveMockEnvironment : public Environment {
public:
    MoveMockEnvironment(std::string desc = "", std::string exploreDesc = "", 
                   Item* item = nullptr, NPC* npc = nullptr)
        : Environment(desc, exploreDesc, item, npc) {}
    
    void Enter() override { entered = true; }
    void Exit() override { exited = true; }
    void s1Method() override {}
    void s2Method() override {}

    bool entered = false;
    bool exited = false;
};

class MoveTest : public ::testing::Test {
protected:
    void SetUp() override {
        env1 = std::make_unique<MoveMockEnvironment>("Room 1", "A dark room");
        env2 = std::make_unique<MoveMockEnvironment>("Room 2", "A bright room");
        player = std::make_unique<Player>(env1.get(), 100);
    }

    void TearDown() override {
        // Clean up if needed
    }

    std::unique_ptr<MoveMockEnvironment> env1;
    std::unique_ptr<MoveMockEnvironment> env2;
    std::unique_ptr<Player> player;
};

TEST_F(MoveTest, ConstructorInitializesProperly) {
    Move move("Go to room 2", player.get(), env2.get());
    EXPECT_EQ(move.getDescription(), "Go to room 2");
}

TEST_F(MoveTest, CanPerformWhenConditionsMet) {
    Move move("Go to room 2", player.get(), env2.get());
    env1->setCanMoveForward(true);
    EXPECT_TRUE(move.canPerform());
}

TEST_F(MoveTest, CannotPerformWhenNextEnvIsNull) {
    Move move("Go nowhere", player.get(), nullptr);
    EXPECT_FALSE(move.canPerform());
}

TEST_F(MoveTest, CannotPerformWhenMovementBlocked) {
    Move move("Go to room 2", player.get(), env2.get());
    env1->setCanMoveForward(false);
    EXPECT_FALSE(move.canPerform());
}

TEST_F(MoveTest, PerformSuccessfullyMovesPlayer) {
    Move move("Go to room 2", player.get(), env2.get());
    env1->setCanMoveForward(true);
    
    move.perform();
    
    EXPECT_EQ(player->getEnvironment(), env2.get());
    EXPECT_TRUE(static_cast<MoveMockEnvironment*>(env1.get())->exited);
    EXPECT_TRUE(static_cast<MoveMockEnvironment*>(env2.get())->entered);
}

TEST_F(MoveTest, PerformDoesNothingWhenCannotPerform) {
    Move move("Go to room 2", player.get(), env2.get());
    env1->setCanMoveForward(false);
    
    move.perform();
    

    EXPECT_EQ(player->getEnvironment(), env1.get());
    EXPECT_FALSE(static_cast<MoveMockEnvironment*>(env1.get())->exited);
    EXPECT_FALSE(static_cast<MoveMockEnvironment*>(env2.get())->entered);
}

TEST_F(MoveTest, PerformDoesNothingWhenNextEnvIsNull) {
    Move move("Go nowhere", player.get(), nullptr);
    
    move.perform();
    

    EXPECT_EQ(player->getEnvironment(), env1.get());
}
/*TEST_F(MoveTest, MoveWithNullPlayer) {
    Move move("Go to room 2", nullptr, env2.get());
    

    EXPECT_FALSE(move.canPerform());
    move.perform(); 
}
    */

TEST_F(MoveTest, MoveBetweenMultipleEnvironments) {
    auto env3 = std::make_unique<MoveMockEnvironment>("Room 3", "A mysterious room");
    

    Move move1("Go to room 2", player.get(), env2.get());
    env1->setCanMoveForward(true);
    move1.perform();
    EXPECT_EQ(player->getEnvironment(), env2.get());
    

    Move move2("Go to room 3", player.get(), env3.get());
    env2->setCanMoveForward(true);
    move2.perform();
    EXPECT_EQ(player->getEnvironment(), env3.get());
    

    EXPECT_TRUE(static_cast<MoveMockEnvironment*>(env1.get())->exited);
    EXPECT_TRUE(static_cast<MoveMockEnvironment*>(env2.get())->entered);
    EXPECT_TRUE(static_cast<MoveMockEnvironment*>(env2.get())->exited);
    EXPECT_TRUE(static_cast<MoveMockEnvironment*>(env3.get())->entered);
}
