#include "Action.h"
#include "Player.h"
#include "Environment.h"
#include "Item.h"
#include <gtest/gtest.h>
#include <memory>

class ActionMockPlayer : public Player {
public:
    explicit ActionMockPlayer() : Player(nullptr, 100), initialHealth(100) {}
    
    int getHealthChanges() const {
        return (initialHealth != getHealth()) ? 1 : 0;
    }

    const int initialHealth;
};

class MockEnvironment : public Environment {
public:
    MockEnvironment() : Environment("Test", "Test Explore", nullptr, nullptr) {}
    
    bool enterCalled = false;
    bool exitCalled = false;
    bool actionAdded = false;
    
    void Enter() override { enterCalled = true; }
    void Exit() override { exitCalled = true; }
    void s1Method() override {}
    void s2Method() override {}
    
    void addAction(Action* a) {
        Environment::addAction(a);
        actionAdded = true;
    }
};

class TestAction : public Action {
public:
    explicit TestAction(Player* p) : Action("Test Action", p) {}
    
    void perform() override {
        if (player) {
            player->setHealth(player->getHealth() - 10);
        }
    }
    
    bool canPerform() const override {
        return player && player->getHealth() > 0;
    }
};

class ActionTest : public ::testing::Test {
    protected:
        ActionMockPlayer* player;
        MockEnvironment* env;
        

        TestAction* action;
        /*
        void SetUp() override {
            player = new ActionMockPlayer();
            env = new MockEnvironment();
            action = new TestAction(player);
        }
        
        void TearDown() override {

            if (!env->actionAdded) {
                delete action;
            }
            delete env; 
            delete player;

            env = nullptr;
            player = nullptr;
            action = nullptr;
        }
    };
    */

TEST_F(ActionTest, ConstructorSetsDescriptionAndPlayer) {
    EXPECT_EQ(action->getDescription(), "Test Action");
    EXPECT_EQ(action->canPerform(), true);
}


TEST_F(ActionTest, PerformReducesPlayerHealth) {
    const int initialHealth = player->getHealth();
    action->perform();
    EXPECT_EQ(player->getHealth(), initialHealth - 10);
}

TEST_F(ActionTest, PerformDoesNothingWithNullPlayer) {
    TestAction nullAction(nullptr);
    EXPECT_NO_THROW(nullAction.perform());
}

TEST_F(ActionTest, CanPerformChecksPlayerState) {
    EXPECT_TRUE(action->canPerform());
    player->setHealth(0);
    EXPECT_FALSE(action->canPerform());
    
    TestAction nullAction(nullptr);
    EXPECT_FALSE(nullAction.canPerform());
}

TEST_F(ActionTest, EnvironmentManagesActions) {
    env->addAction(action);
    EXPECT_TRUE(env->actionAdded);
    EXPECT_FALSE(env->getActions().empty());
    
    action = nullptr;
    
    env->removeAction("Test Action");
    EXPECT_TRUE(env->getActions().empty());
}


TEST_F(ActionTest, PlayerHealthChangesTracked) {
    const int initialHealth = player->getHealth();
    action->perform();
    EXPECT_EQ(player->getHealth(), initialHealth - 10);
}


TEST_F(ActionTest, NullPlayerInConstructor) {
    Action* nullAction = new TestAction(nullptr);
    EXPECT_FALSE(nullAction->canPerform());
    EXPECT_NO_THROW(nullAction->perform());
    delete nullAction;
}