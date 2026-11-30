#include <gtest/gtest.h>
#include <quantrisk/pricing/ZeroCouponBond.hppc>
#include <quantrisk/pricing/InstrumentRegistry.hpp>
#include <memory>
#include <stdexcept>

using namespace quantrisk;

TEST(InstrumentRegistry, AddAndFind) {
    InstrumentRegistry registry;
    registry.add(std::make_unique<ZeroCouponBond>("ZCB-1", 1000.0, 5.0));

    const Instrument* found = registry.find("ZCB-1");

    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getId(), "ZCB-1");
    EXPECT_EQ(registry.size(), 1u);
}

TEST(InstrumentRegistry, FindMissingReturnsNull) {
    InstrumentRegistry registry;

    EXPECT_EQ(registry.find("NOPE"), nullptr);
}

TEST(InstrumentRegistry, DuplicateIdThrows) {
  InstrumentRegistry registry;
  registry.add(std::make_unique<ZeroCouponBond>("ZCB-1", 1000.0, 5.0));
  
  EXPECT_THROW(registry.add(std::make_unique<ZeroCouponBond>("ZCB-1", 1000.0, 5.0)), std::invalid_argument);

  EXPECT_EQ(registry.size(), 1u);
}

TEST(InstrumentRegistry, NullThrows) {
  InstrumentRegistry registry;
  EXPECT_THROW(registry.add(nullptr), std::invalid_argument);
  EXPECT_EQ(registry.size(), 0u);
}

TEST(InstrumentRegistry, RemoveWorks) {
  InstrumentRegistry registry;
  registry.add(std::make_unique<ZeroCouponBond>("ZCB-1", 1000.0, 5.0));
  EXPECT_TRUE(registry.remove("ZCB-1"));
  EXPECT_EQ(registry.find("ZCB-1"), nullptr);
  EXPECT_EQ(registry.size(), 0u);
}

TEST(InstrumentRegistry, RemoveMissingReturnsFalse) {
  InstrumentRegistry registry;
  EXPECT_FALSE(registry.remove("NOPE"));
}

TEST(InstrumentRegistry, SortedByMaturity) {
  InstrumentRegistry registry;

  registry.add(std::make_unique<ZeroCouponBond>("ZCB-1", 1000.0, 5.0));
  registry.add(std::make_unique<ZeroCouponBond>("BAC-2", 2000.0, 1.0));
  registry.add(std::make_unique<ZeroCouponBond>("FGE-3", 3000.0, 3.0));

  const std::vector<const Instrument*>& maturities = registry.sortedByMaturity();

  ASSERT_EQ(maturities.size(), 3u);

  EXPECT_DOUBLE_EQ(maturities[0]->maturity(), 1.0);
  EXPECT_DOUBLE_EQ(maturities[1]->maturity(), 3.0);
  EXPECT_DOUBLE_EQ(maturities[2]->maturity(), 5.0);
}

TEST(InstrumentRegistry, MaturingBefore) {
  InstrumentRegistry registry;
  registry.add(std::make_unique<ZeroCouponBond>("ZCB-1", 1000.0, 1.0));
  registry.add(std::make_unique<ZeroCouponBond>("BAC-2", 2000.0, 3.0));
  registry.add(std::make_unique<ZeroCouponBond>("FGE-3", 3000.0, 5.0));

  std::vector<const Instrument*> result = registry.maturingBefore(0.0);
  EXPECT_EQ(result.size(), 0u);
  
  result = registry.maturingBefore(3.0);
  ASSERT_EQ(result.size(), 1u);
  EXPECT_DOUBLE_EQ(result[0]->maturity(), 1.0);

  result = registry.maturingBefore(4.0);
  EXPECT_EQ(result.size(), 2u);

  result = registry.maturingBefore(10.0);
  EXPECT_EQ(result.size(), 3u);
}