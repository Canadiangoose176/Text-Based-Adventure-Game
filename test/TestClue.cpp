#include "Clue.h"
#include "Player.h"
#include <gtest/gtest.h>
#include <memory>

class ClueMockPlayer : public Player {
    public:
        explicit ClueMockPlayer() : Player(nullptr, 100) {
            healthWasSet = false;
            lastHealthValue = 100;
        }
        
        // Track method calls
        bool healthWasSet;
        int lastHealthValue;
        
        void setHealth(int newHP) {
            lastHealthValue = newHP;  // Record before calling base
            Player::setHealth(newHP);
            healthWasSet = true;
        }
};
    
    
    
class TestClue : public ::testing::Test {
    protected:
        Clue* clue;
        ClueMockPlayer* player;
        
        void SetUp() override {
            player = new ClueMockPlayer();
            clue = new Clue("Mystery Note", "The treasure is under the oak tree");
        }
        
        void TearDown() override {
        }
    };      
        
// Constructor tests
TEST_F(TestClue, ConstructorSetsNameAndHint) {
    EXPECT_EQ(clue->getDescription(), "Mystery Note");
    EXPECT_EQ(clue->getHint(), "The treasure is under the oak tree");
}


TEST_F(TestClue, UseOutputsHint) {
    player->lastHealthValue = player->getHealth();

    testing::internal::CaptureStdout();
    clue->use(player);
    std::string output = testing::internal::GetCapturedStdout();
    
    EXPECT_NE(output.find("The treasure is under the oak tree"), std::string::npos);
    EXPECT_TRUE(player->healthWasSet);
    EXPECT_EQ(player->lastHealthValue, 100);
}

TEST_F(TestClue, UseWithNullPlayerDoesNotCrash) {
    // Redirect cout to avoid segmentation fault
    std::streambuf* original = std::cout.rdbuf();
    std::cout.rdbuf(nullptr);
    
    EXPECT_NO_THROW(clue->use(nullptr));
    
    std::cout.rdbuf(original); // Restore
}

// Hint access test
TEST_F(TestClue, GetHintReturnsCorrectString) {
    EXPECT_EQ(clue->getHint(), "The treasure is under the oak tree");
}


TEST_F(TestClue, EmptyClueWorks) {
    Clue emptyClue("", "");
    testing::internal::CaptureStdout();
    emptyClue.use(player);
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.empty() || output == "\n");
}