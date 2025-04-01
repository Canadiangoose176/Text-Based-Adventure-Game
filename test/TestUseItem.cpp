#include "UseItem.h"
#include "Player.h"
#include "Item.h"
#include <iostream>
#include <sstream>
#include <gtest/gtest.h>

class UseMockItem : public Item {
public:
    bool used = false;
    Player* lastTarget = nullptr;
    
    UseMockItem() : Item("Test Item") {}
    
    void use(Player* target) override {
        used = true;
        lastTarget = target;
    }
};

class TestUseItem : public ::testing::Test {
protected:
    Player* player;
    UseMockItem* item;
    UseItem* useItemAction;

    void SetUp() override {
        player = new Player();
        item = new UseMockItem();
        useItemAction = new UseItem(player, item);
    }

    void TearDown() override {
        delete useItemAction;
        delete item;
        delete player;
    }
};

TEST_F(TestUseItem, ConstructorInitializesCorrectly) {
    EXPECT_EQ(useItemAction->getDescription(), "Use item");
}

TEST_F(TestUseItem, CanPerformWhenItemInInventory) {
    EXPECT_FALSE(useItemAction->canPerform());
    player->getInventory()->addItem(item);
    
    EXPECT_TRUE(useItemAction->canPerform());
}

TEST_F(TestUseItem, PerformUsesItemCorrectly) {
    player->getInventory()->addItem(item);
    
    EXPECT_FALSE(item->used);
    EXPECT_EQ(item->lastTarget, nullptr);
    
    useItemAction->perform();
    
    EXPECT_TRUE(item->used);
    EXPECT_EQ(item->lastTarget, player);
}

/*TEST_F(TestUseItem, PerformWithoutItemInInventory) {
    EXPECT_FALSE(useItemAction->canPerform());

    EXPECT_NO_THROW(useItemAction->perform());

    EXPECT_FALSE(item->used);
    EXPECT_EQ(item->lastTarget, nullptr);
}*/
/*
TEST_F(TestUseItem, PerformWithNullItem) {

    UseItem nullItemAction(player, nullptr);
    
    EXPECT_FALSE(nullItemAction.canPerform());
    
    testing::internal::CaptureStdout();
    EXPECT_NO_THROW(nullItemAction.perform());
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Invalid item") != std::string::npos);
}

TEST_F(TestUseItem, PerformWithNullPlayer) {

    UseItem nullPlayerAction(nullptr, item);
    
    EXPECT_FALSE(nullPlayerAction.canPerform());
    
    testing::internal::CaptureStdout();
    EXPECT_NO_THROW(nullPlayerAction.perform());
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_FALSE(item->used);
    EXPECT_EQ(item->lastTarget, nullptr);
    EXPECT_TRUE(output.find("Invalid player") != std::string::npos);
}

TEST_F(TestUseItem, PerformOutputsCorrectDescription) {
    player->getInventory()->addItem(item);
    
    testing::internal::CaptureStdout();
    useItemAction->perform();
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(output.find("Using: Test Item") != std::string::npos);
}
*/