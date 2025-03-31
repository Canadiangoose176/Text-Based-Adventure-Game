#include "Inventory.h"
#include "Item.h"
#include "Player.h"
#include "gtest/gtest.h"

class MockInvItem : public Item {
    public:
        MockInvItem() : Item("MockInvItem") {}
        explicit MockInvItem(const std::string& desc) : Item(desc) {}
    
        void use(Player* /*target*/) override {}  // Commented parameter name
    };

class InventoryTest : public ::testing::Test {
protected:
    Inventory inv;
    MockInvItem* item1;
    MockInvItem* item2;

    void SetUp() override {
        item1 = new MockInvItem("Sword");
        item2 = new MockInvItem("Potion");
    }

    void TearDown() {
        item1 = nullptr;
        item2 = nullptr;
        delete item1;  // Add these
        delete item2;
    }
};

TEST_F(InventoryTest, DefaultConstructorCreatesEmptyInventory) {
    EXPECT_EQ(inv.size(), 0);
    EXPECT_TRUE(inv.getItems().empty());
}

TEST_F(InventoryTest, AddItemIncreasesSize) {
    inv.addItem(item1);
    EXPECT_EQ(inv.size(), 1);
    inv.addItem(item2);
    EXPECT_EQ(inv.size(), 2);
}

TEST_F(InventoryTest, AddItemStoresItemCorrectly) {
    inv.addItem(item1);
    const auto& items = inv.getItems();
    EXPECT_EQ(items[0]->getDescription(), "Sword");
}

TEST_F(InventoryTest, RemoveItemDecreasesSize) {
    inv.addItem(item1);
    inv.addItem(item2);
    inv.removeItem(item1);
    EXPECT_EQ(inv.size(), 1);
}

TEST_F(InventoryTest, RemoveItemDeletesItem) {
    inv.addItem(item1);
    inv.addItem(item2);
    inv.removeItem(item1);
    const auto& items = inv.getItems();
    ASSERT_EQ(items.size(), 1);
    EXPECT_EQ(items[0], item2);  // More precise check
    item1 = nullptr;  // Prevent double-delete
}

TEST_F(InventoryTest, RemoveNonExistentItemDoesNothing) {
    inv.addItem(item1);
    MockInvItem* unusedItem = new MockInvItem("Unused");
    inv.removeItem(unusedItem); // Shouldn't affect inventory
    delete unusedItem;
    EXPECT_EQ(inv.size(), 1);
}

TEST_F(InventoryTest, HasItemReturnsTrueForContainedItem) {
    inv.addItem(item1);
    EXPECT_TRUE(inv.hasItem(item1));
}

TEST_F(InventoryTest, HasItemReturnsFalseForNonContainedItem) {
    inv.addItem(item1);
    EXPECT_FALSE(inv.hasItem(item2));
}

TEST_F(InventoryTest, GetItemsReturnsCorrectItems) {
    inv.addItem(item1);
    inv.addItem(item2);
    const auto& items = inv.getItems();
    ASSERT_EQ(items.size(), 2);
    EXPECT_EQ(items[0]->getDescription(), "Sword");
    EXPECT_EQ(items[1]->getDescription(), "Potion");
}

TEST_F(InventoryTest, SizeReturnsCorrectCount) {
    EXPECT_EQ(inv.size(), 0);
    inv.addItem(item1);
    EXPECT_EQ(inv.size(), 1);
    inv.addItem(item2);
    EXPECT_EQ(inv.size(), 2);
    inv.removeItem(item1);
    EXPECT_EQ(inv.size(), 1);
}

TEST_F(InventoryTest, RemoveAllItemsMakesInventoryEmpty) {
    inv.addItem(item1);
    inv.addItem(item2);
    inv.removeItem(item1);
    inv.removeItem(item2);
    EXPECT_EQ(inv.size(), 0);
    EXPECT_TRUE(inv.getItems().empty());
}

TEST_F(InventoryTest, HandlesNullptrSafely) {
    inv.addItem(nullptr);
    EXPECT_EQ(inv.size(), 0); // Should match your implementation
    EXPECT_TRUE(inv.getItems().empty());
}

TEST_F(InventoryTest, AddNullItemFailsSafely) {
    inv.addItem(nullptr);
    EXPECT_EQ(inv.size(), 0);  // Expect nullptr to be rejected
}

TEST_F(InventoryTest, RemoveNullItemFailsSafely) {
    inv.addItem(item1);
    inv.removeItem(nullptr);
    EXPECT_EQ(inv.size(), 1);  // Size unchanged
}

TEST_F(InventoryTest, RemoveItemDeletesOnlyOnce) {
    inv.addItem(item1);
    inv.removeItem(item1);  // Inventory deletes item1
    item1 = nullptr;       // Prevent TearDown from double-deleting
    EXPECT_EQ(inv.size(), 0);
}

TEST_F(InventoryTest, RemoveNonExistentItemIsSafe) {
    MockInvItem* externalItem = new MockInvItem("External");
    inv.removeItem(externalItem);  // Should not crash
    delete externalItem;  // Clean up our own item
}
