#include "ViewInventory.h"
#include "Player.h"
#include "Item.h"
#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <vector>

class VIMockItem : public Item {
public:
    explicit VIMockItem(const std::string& desc) : Item(desc) {}
    void use(Player* /*player*/) override {
        std::cout << "Using " << getDescription() << std::endl;
    }
};

class ViewInventoryTest : public ::testing::Test {
protected:
    Player* player;
    ViewInventory* viewInventory;
    std::vector<Item*> testItems;
    std::streambuf* originalCin;
    std::streambuf* originalCout;
    std::stringstream inputBuffer;
    std::stringstream outputBuffer;

    void SetUp() override {
        player = new Player(nullptr, 100);
        viewInventory = new ViewInventory(player);
        
        testItems.push_back(new VIMockItem("Sword"));
        testItems.push_back(new VIMockItem("Potion"));
        testItems.push_back(new VIMockItem("Key"));
        
        for (auto item : testItems) {
            player->getInventory()->addItem(item);
        }

        originalCin = std::cin.rdbuf();
        originalCout = std::cout.rdbuf();
        std::cout.rdbuf(outputBuffer.rdbuf());
    }

    void TearDown() override {
        std::cin.rdbuf(originalCin);
        std::cout.rdbuf(originalCout);
        
        delete viewInventory;
        delete player;
        
        for (auto item : testItems) {
            delete item;
        }
    }

    void simulateInput(int value) {
        inputBuffer << value << "\n";
        std::cin.rdbuf(inputBuffer.rdbuf());
    }

    std::string getOutput() {
        return outputBuffer.str();
    }

    void clearOutput() {
        outputBuffer.str("");
        outputBuffer.clear();
    }
};

TEST_F(ViewInventoryTest, ConstructorInitializesCorrectly) {
    EXPECT_EQ(viewInventory->getDescription(), "view inventory");
    EXPECT_TRUE(viewInventory->canPerform());
}

TEST_F(ViewInventoryTest, PerformShowsInventory) {
    simulateInput(99);
    viewInventory->perform();
    
    std::string output = getOutput();
    EXPECT_NE(output.find("==== Inventory ===="), std::string::npos);
    EXPECT_NE(output.find("- 0: Sword"), std::string::npos);
    EXPECT_NE(output.find("- 1: Potion"), std::string::npos);
    EXPECT_NE(output.find("- 2: Key"), std::string::npos);
    EXPECT_NE(output.find("================"), std::string::npos);
}

TEST_F(ViewInventoryTest, PerformHandlesEmptyInventory) {

    Player* freshPlayer = new Player(nullptr, 100);
    ViewInventory freshViewInventory(freshPlayer);
    
    simulateInput(99);
    clearOutput();
    freshViewInventory.perform();
    
    std::string output = getOutput();
    EXPECT_NE(output.find("Your inventory is empty."), std::string::npos)
        << "Actual output was:\n" << output;
    

    delete freshPlayer;
    
}


TEST_F(ViewInventoryTest, ItemSelectionWorks) {
    simulateInput(1); 
    clearOutput();
    viewInventory->perform();
    
    std::string output = getOutput();
    EXPECT_NE(output.find("Using Potion"), std::string::npos);
}

TEST_F(ViewInventoryTest, ExitSelectionWorks) {
    simulateInput(99); 
    viewInventory->perform();
    
    std::string output = getOutput();
    EXPECT_NE(output.find("Exiting inventory view."), std::string::npos);
}

TEST_F(ViewInventoryTest, InvalidSelectionHandled) {
    simulateInput(5);
    viewInventory->perform();
    
    std::string output = getOutput();
    EXPECT_NE(output.find("Invalid selection."), std::string::npos);
}

TEST_F(ViewInventoryTest, NullPlayerDoesNotCrash) {
    ViewInventory nullView(nullptr);
    simulateInput(99);
    
    EXPECT_NO_THROW(nullView.perform());
}

TEST_F(ViewInventoryTest, CanPerformAlwaysTrue) {
    EXPECT_TRUE(viewInventory->canPerform());
    

    ViewInventory nullView(nullptr);
    EXPECT_TRUE(nullView.canPerform());
    

    player->setHealth(0);
    EXPECT_TRUE(viewInventory->canPerform());
}