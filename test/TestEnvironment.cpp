#include "Environment.h"
#include "Action.h"
#include "Item.h"
#include "NPC.h"
#include <gtest/gtest.h>
#include <memory>

class MockAction : public Action {
    public:
        bool performed = false;
        bool canPerformValue = true;
        
        MockAction(Player* p = nullptr) : Action("Mock Action", p) {}
        
        void perform() override { performed = true; }
        bool canPerform() const override { return canPerformValue; }
    };
    
    class EnvMockItem : public Item {
    public:
        bool used = false;
        Player* lastUsedOn = nullptr;
        EnvMockItem() : Item("Mock Item") {}
        void use(Player* target) override { 
            used = true; 
            lastUsedOn = target;  
        }
    };
    
    class TestEnvironment : public Environment {
    public:
        TestEnvironment() : Environment("Test Env", "Test Explore", nullptr, nullptr) {}
        
        void Enter() override {}
        void Exit() override {}
        void s1Method() override {}
        void s2Method() override {}
    };
    
    class EnvironmentTest : public ::testing::Test {
        protected:
            TestEnvironment* env;
            
            void SetUp() override {
                env = new TestEnvironment();
            }
            
            void TearDown() override {
                delete env;
            }
        };


TEST_F(EnvironmentTest, ConstructorInitializesValues) {
    EXPECT_EQ(env->getDescription(), "Test Env");
    EXPECT_EQ(env->getExploreDescription(), "Test Explore");
    EXPECT_EQ(env->getContainedItem(), nullptr);
    EXPECT_EQ(env->getContainedNPC(), nullptr);
    EXPECT_TRUE(env->getCanMoveForward());
}

TEST_F(EnvironmentTest, AddActionAddsToAvailableActions) {
    MockAction* action = new MockAction();  
    env->addAction(action);
    const auto& actions = env->getActions();
    ASSERT_FALSE(actions.empty());
    EXPECT_EQ(actions[0]->getDescription(), "Mock Action");

}


TEST_F(EnvironmentTest, RemoveActionRemovesFromAvailableActions) {
    MockAction* action = new MockAction();
    env->addAction(action);
    env->removeAction("Mock Action");
    EXPECT_TRUE(env->getActions().empty());
}


TEST_F(EnvironmentTest, ClearActionsRemovesAllActions) {
    env->addAction(new MockAction());
    env->addAction(new MockAction());
    env->clearActions();
    EXPECT_TRUE(env->getActions().empty());
}

TEST_F(EnvironmentTest, SetContainedItemUpdatesItem) {
    EnvMockItem* item = new EnvMockItem();
    env->setContainedItem(item);
    EXPECT_EQ(env->getContainedItem(), item);
    EXPECT_EQ(env->getContainedItem()->getDescription(), "Mock Item");

}


TEST_F(EnvironmentTest, EnvironmentDestructorDeletesNPC) {
    TestEnvironment* localEnv = new TestEnvironment();
    localEnv->setContainedNPC(new NPC("Test NPC", "Hello", true, 5));
    delete localEnv;
}

// NPC management tests
TEST_F(EnvironmentTest, SetContainedNPCUpdatesNPC) {
    NPC* npc = new NPC("Test NPC", "Hello", true, 5);
    env->setContainedNPC(npc);
    EXPECT_EQ(env->getContainedNPC(), npc);
    EXPECT_EQ(env->getContainedNPC()->getDescription(), "Test NPC");

}

// Movement tests
TEST_F(EnvironmentTest, SetCanMoveForwardUpdatesFlag) {
    env->setCanMoveForward(false);
    EXPECT_FALSE(env->getCanMoveForward());
    env->setCanMoveForward(true);
    EXPECT_TRUE(env->getCanMoveForward());
}

// Display tests 
TEST_F(EnvironmentTest, DescribeOutputsDescription) {
    testing::internal::CaptureStdout();
    env->describe();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("Test Env"), std::string::npos);
    EXPECT_NE(output.find("Test Explore"), std::string::npos);
}

TEST_F(EnvironmentTest, DisplayAvailableActionsShowsPerformableActions) {
    MockAction* action = new MockAction();
    action->canPerformValue = true;
    env->addAction(action);
    
    testing::internal::CaptureStdout();
    env->displayAvailableActions();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Mock Action"), std::string::npos);
}

TEST_F(EnvironmentTest, DisplayAvailableActionsHidesNonPerformableActions) {
    MockAction* action = new MockAction();
    action->canPerformValue = false;
    env->addAction(action);
    
    testing::internal::CaptureStdout();
    env->displayAvailableActions();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_EQ(output.find("Mock Action"), std::string::npos);
}
// Pure virtual function tests
TEST_F(EnvironmentTest, AbstractMethodsCanBeCalled) {
    env->Enter();
    env->Exit();
    env->s1Method();
    env->s2Method();
}
