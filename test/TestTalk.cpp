
#include "Talk.h"
#include "Player.h"
#include "NPC.h"
#include <gtest/gtest.h>
#include <memory>
#include <sstream>


class MockNPC : public NPC {
public:
    MockNPC(std::string desc = "Test NPC", 
           std::string msg = "Hello", 
           bool friendly = true, 
           int strength = 1)
        : NPC(desc, msg, friendly, strength) {}
    

};

class TalkTest : public ::testing::Test {
protected:
    void SetUp() override {
        player = std::make_unique<Player>();
        friendlyNPC = std::make_unique<MockNPC>("Friendly NPC", "Nice to meet you!", true, 5);
        hostileNPC = std::make_unique<MockNPC>("Hostile NPC", "I'll fight you!", false, 10);
        nullNPCTest = nullptr;
    }

    void TearDown() override {
    }

    std::unique_ptr<Player> player;
    std::unique_ptr<MockNPC> friendlyNPC;
    std::unique_ptr<MockNPC> hostileNPC;
    NPC* nullNPCTest;
};

TEST_F(TalkTest, ConstructorInitializesProperly) {
    Talk talk(player.get(), friendlyNPC.get());
    EXPECT_EQ(talk.getDescription(), "Talk to Friendly NPC");
    EXPECT_NO_THROW(talk.canPerform());
}

TEST_F(TalkTest, CanPerformWithValidNPC) {
    Talk talk1(player.get(), friendlyNPC.get());
    EXPECT_TRUE(talk1.canPerform());

    Talk talk2(player.get(), hostileNPC.get());
    EXPECT_TRUE(talk2.canPerform());
}
/*
TEST_F(TalkTest, CannotPerformWithNullNPC) {

    Talk talk(player.get(), nullptr);
    EXPECT_FALSE(talk.canPerform());
    

    EXPECT_EQ(talk.getDescription(), "Talk to [invalid]");
    

    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    talk.perform();
    
    std::cout.rdbuf(old);
    std::string output = buffer.str();
    EXPECT_NE(output.find("You cannot talk to [invalid]"), std::string::npos);
}
*/
TEST_F(TalkTest, PerformOutputsCorrectMessage) {
    Talk talk(player.get(), friendlyNPC.get());
    

    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    talk.perform();
    
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    EXPECT_NE(output.find("You talk to Friendly NPC"), std::string::npos);
    EXPECT_NE(output.find("NPC says: Nice to meet you!"), std::string::npos);
}
/*
TEST_F(TalkTest, PerformHandlesNullNPCGracefully) {
    Talk talk(player.get(), nullNPCTest);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    EXPECT_NO_THROW(talk.perform());
    
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    EXPECT_NE(output.find("You cannot talk to "), std::string::npos);
}
*/
TEST_F(TalkTest, PerformWithDifferentNPCTypes) {
    Talk hostileTalk(player.get(), hostileNPC.get());
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    hostileTalk.perform();
    
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    EXPECT_NE(output.find("You talk to Hostile NPC"), std::string::npos);
    EXPECT_NE(output.find("NPC says: I'll fight you!"), std::string::npos);
}

TEST_F(TalkTest, NullPlayerSafetyChecks) {
    Talk talk(nullptr, friendlyNPC.get());
    

    EXPECT_NO_THROW(talk.canPerform());
    EXPECT_TRUE(talk.canPerform()); 
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    EXPECT_NO_THROW(talk.perform());
    
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    EXPECT_NE(output.find("You talk to Friendly NPC"), std::string::npos);
}
/*
TEST_F(TalkTest, DescriptionUpdatesWhenNPCChanges) {
    Talk talk(player.get(), friendlyNPC.get());
    std::string initialDesc = talk.getDescription();
    
    friendlyNPC->setDescription("Changed NPC");

    EXPECT_EQ(talk.getDescription(), initialDesc);
    

    Talk newTalk(player.get(), friendlyNPC.get());
    EXPECT_EQ(newTalk.getDescription(), "Talk to Changed NPC");
}
*/