#include <gtest/gtest.h>

#include <memory>
#include <sstream>

#include "bear.h"
#include "bittern.h"
#include "desman.h"
#include "factory.h"
#include "npc.h"

TEST(FightRules, BearAttacks) {
  auto bear = std::make_shared<Bear>("Misha", 0, 0);
  auto defender_bear = std::make_shared<Bear>("Grizzly", 0, 0);
  auto defender_bittern = std::make_shared<Bittern>("Birdie", 0, 0);
  auto defender_desman = std::make_shared<Desman>("Stinky", 0, 0);

  EXPECT_FALSE(defender_bear->accept(bear));
  EXPECT_TRUE(defender_bittern->accept(bear));
  EXPECT_TRUE(defender_desman->accept(bear));
}

TEST(FightRules, BitternAttacks) {
  auto bittern = std::make_shared<Bittern>("Attacker", 0, 0);
  auto defender_bear = std::make_shared<Bear>("Grizzly", 0, 0);
  auto defender_bittern = std::make_shared<Bittern>("Birdie", 0, 0);
  auto defender_desman = std::make_shared<Desman>("Stinky", 0, 0);

  EXPECT_FALSE(defender_bear->accept(bittern));
  EXPECT_FALSE(defender_bittern->accept(bittern));
  EXPECT_FALSE(defender_desman->accept(bittern));
}

TEST(FightRules, DesmanAttacks) {
  auto desman = std::make_shared<Desman>("Attacker", 0, 0);
  auto defender_bear = std::make_shared<Bear>("Grizzly", 0, 0);
  auto defender_bittern = std::make_shared<Bittern>("Birdie", 0, 0);
  auto defender_desman = std::make_shared<Desman>("Stinky", 0, 0);

  EXPECT_TRUE(defender_bear->accept(desman));
  EXPECT_FALSE(defender_bittern->accept(desman));
  EXPECT_FALSE(defender_desman->accept(desman));
}

TEST(NPCLogic, DistanceCheck) {
  auto n1 = std::make_shared<Bear>("A", 0, 0);
  auto n2 = std::make_shared<Bear>("B", 3, 4);

  EXPECT_TRUE(n1->is_close(n2, 5));
  EXPECT_FALSE(n1->is_close(n2, 4));
  EXPECT_TRUE(n1->is_close(n2, 10));
}

TEST(FactoryTest, LoadFromStream) {
  std::stringstream ss;
  ss << "1\nYogi\n100\n200";

  auto npc = factory(ss);

  ASSERT_NE(npc, nullptr);
  EXPECT_EQ(npc->name, "Yogi");
  EXPECT_EQ(npc->x, 100);
  EXPECT_EQ(npc->y, 200);

  auto bear_ptr = std::dynamic_pointer_cast<Bear>(npc);
  EXPECT_TRUE(bear_ptr != nullptr);
}

TEST(FactoryTest, CreateDirectly) {
  auto npc = factory(BearType, "Pooh", 10, 20);
  ASSERT_NE(npc, nullptr);
  EXPECT_EQ(npc->name, "Pooh");
  EXPECT_EQ(npc->x, 10);
  EXPECT_EQ(npc->y, 20);
}