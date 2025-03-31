#include "Item.h"
#include "Player.h"
#include <gtest/gtest.h>
#include <memory>

// Mock Player for testing
class ItemMockPlayer : public Player {
public:
    ItemMockPlayer() : Player(nullptr, 100) {} // Assuming Player has this constructor
    //void mockEffect() {} // For testing item effects
};

// Concrete testable Item
class TestableItem : public Item {
public:
    TestableItem() : Item() {}
    explicit TestableItem(const std::string& desc) : Item(desc) {}
    
    bool used = false;
    Player* lastUsedOn = nullptr;
    
    void use(Player* target) override {
        used = true;
        lastUsedOn = target;
        // Actual items would modify player state here
    }
};

class ItemTest : public ::testing::Test {
protected:
    TestableItem* basicItem;
    TestableItem* namedItem;
    ItemMockPlayer* player;

    void SetUp() override {
        basicItem = new TestableItem();
        namedItem = new TestableItem("Health Potion");
        player = new ItemMockPlayer();
    }

    void TearDown() override {
        delete basicItem;
        delete namedItem;
        delete player;
    }
};

// Constructor tests
TEST_F(ItemTest, DefaultConstructorSetsEmptyDescription) {
    EXPECT_EQ(basicItem->getDescription(), "");
}

TEST_F(ItemTest, ParameterizedConstructorSetsDescription) {
    EXPECT_EQ(namedItem->getDescription(), "Health Potion");
}

// Description tests
TEST_F(ItemTest, GetDescriptionReturnsCorrectValue) {
    TestableItem item("Magic Sword");
    EXPECT_EQ(item.getDescription(), "Magic Sword");
}

TEST_F(ItemTest, DescriptionPersistsAfterCopy) {
    TestableItem original("Original");
    TestableItem copy = original;
    EXPECT_EQ(copy.getDescription(), "Original");
}

// Usage tests
TEST_F(ItemTest, UseMethodSetsUsedFlag) {
    basicItem->use(player);
    EXPECT_TRUE(basicItem->used);
}

TEST_F(ItemTest, UseMethodCapturesTarget) {
    basicItem->use(player);
    EXPECT_EQ(basicItem->lastUsedOn, player);
}

TEST_F(ItemTest, UseWithNullptrIsSafe) {
    EXPECT_NO_THROW(basicItem->use(nullptr));
    EXPECT_TRUE(basicItem->used); // Implementation detail - your choice
}

// Edge cases
TEST(ItemStandaloneTest, EmptyDescriptionWhenDefaultConstructed) {
    TestableItem item;
    EXPECT_TRUE(item.getDescription().empty());
}

TEST(ItemStandaloneTest, LongDescriptionIsPreserved) {
    const std::string longDesc(1000, 'x');
    TestableItem item(longDesc);
    EXPECT_EQ(item.getDescription(), longDesc);
}

// Virtual destructor test
TEST(ItemStandaloneTest, CanDeleteThroughBasePointer) {
    Item* item = new TestableItem();
    EXPECT_NO_THROW(delete item);
}