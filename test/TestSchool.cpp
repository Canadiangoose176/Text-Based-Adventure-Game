#include "School.h"
#include "Action.h"
#include "Item.h"
#include "NPC.h"
#include <gtest/gtest.h>
#include <memory>

class MockSchoolAction : public Action {
    public:
        bool performed = false;
        bool canPerformValue = true;
        
        MockSchoolAction(Player* p = nullptr) : Action("Mock Action", p) {}
        
        void perform() override { performed = true; }
        bool canPerform() const override { return canPerformValue; }
    };
    
    class MockSchoolItem : public Item {
    public:
        bool used = false;
        Player* lastUsedOn = nullptr;
        MockSchoolItem() : Item("Mock Item") {}
        void use(Player* target) override { 
            used = true; 
            lastUsedOn = target;  
        }
    };
    
    class TestSchool : public School {
    public:
        TestSchool() : School("Test Env", "Test Explore", nullptr) {}
        
        void Enter() override {}
        void Exit() override {}
        void s1Method() override {}
        void s2Method() override {}
    };
    
    class SchoolTest : public ::testing::Test {
        protected:
            TestSchool* env;
            
            void SetUp() override {
                env = new TestSchool();
            }
            
            void TearDown() override {
                delete env;
            }
        };


TEST_F(SchoolTest, ConstructorInitializesValues) {
    EXPECT_EQ(env->getDescription(), "Test Env");
    EXPECT_EQ(env->getExploreDescription(), "Test Explore");
    EXPECT_EQ(env->getContainedItem(), nullptr);
    EXPECT_EQ(env->getContainedNPC(), nullptr);
    EXPECT_TRUE(env->getCanMoveForward());
}

TEST_F(SchoolTest, AddActionAddsToAvailableActions) {
    MockSchoolAction* action = new MockSchoolAction();  
    env->addAction(action);
    const auto& actions = env->getActions();
    ASSERT_FALSE(actions.empty());
    EXPECT_EQ(actions[0]->getDescription(), "Mock Action");

}


TEST_F(SchoolTest, RemoveActionRemovesFromAvailableActions) {
    MockSchoolAction* action = new MockSchoolAction();
    env->addAction(action);
    env->removeAction("Mock Action");
    EXPECT_TRUE(env->getActions().empty());
}


TEST_F(SchoolTest, ClearActionsRemovesAllActions) {
    env->addAction(new MockSchoolAction());
    env->addAction(new MockSchoolAction());
    env->clearActions();
    EXPECT_TRUE(env->getActions().empty());
}

TEST_F(SchoolTest, SetContainedItemUpdatesItem) {
    MockSchoolItem* item = new MockSchoolItem();
    env->setContainedItem(item);
    EXPECT_EQ(env->getContainedItem(), item);
    EXPECT_EQ(env->getContainedItem()->getDescription(), "Mock Item");

}


TEST_F(SchoolTest, SchoolDestructorDeletesNPC) {
    TestSchool* localEnv = new TestSchool();
    localEnv->setContainedNPC(new NPC("Test NPC", "Hello", true, 5));
    delete localEnv;
}

// NPC management tests
TEST_F(SchoolTest, SetContainedNPCUpdatesNPC) {
    NPC* npc = new NPC("Test NPC", "Hello", true, 5);
    env->setContainedNPC(npc);
    EXPECT_EQ(env->getContainedNPC(), npc);
    EXPECT_EQ(env->getContainedNPC()->getDescription(), "Test NPC");

}

// Movement tests
TEST_F(SchoolTest, SetCanMoveForwardUpdatesFlag) {
    env->setCanMoveForward(false);
    EXPECT_FALSE(env->getCanMoveForward());
    env->setCanMoveForward(true);
    EXPECT_TRUE(env->getCanMoveForward());
}

// Display tests 
TEST_F(SchoolTest, DescribeOutputsDescription) {
    testing::internal::CaptureStdout();
    env->describe();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("Test Env"), std::string::npos);
    EXPECT_NE(output.find("Test Explore"), std::string::npos);
}

TEST_F(SchoolTest, DisplayAvailableActionsShowsPerformableActions) {
    MockSchoolAction* action = new MockSchoolAction();
    action->canPerformValue = true;
    env->addAction(action);
    
    testing::internal::CaptureStdout();
    env->displayAvailableActions();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("Mock Action"), std::string::npos);
}

TEST_F(SchoolTest, DisplayAvailableActionsHidesNonPerformableActions) {
    MockSchoolAction* action = new MockSchoolAction();
    action->canPerformValue = false;
    env->addAction(action);
    
    testing::internal::CaptureStdout();
    env->displayAvailableActions();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_EQ(output.find("Mock Action"), std::string::npos);
}
// Pure virtual function tests
TEST_F(SchoolTest, AbstractMethodsCanBeCalled) {
    env->Enter();
    env->Exit();
    env->s1Method();
    env->s2Method();
}
