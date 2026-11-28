#include <gtest/gtest.h>

#include <quantrisk/pricing/ZeroCouponBond.hpp>
#include <quantrisk/pricing/FixedRateBond.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>

#include <memory>
#include <stdexcept>
#include <vector>

using namespace quantrisk;

TEST(ZeroCouponBond, ValidConstructionStoresValues) {
    ZeroCouponBond bond("ZCB-1", 1000.0, 5.0);

    EXPECT_EQ(bond.getId(), "ZCB-1");
    EXPECT_DOUBLE_EQ(bond.getNotional(), 1000.0);
    EXPECT_DOUBLE_EQ(bond.maturity(), 5.0);
    EXPECT_EQ(bond.type(), "ZeroCouponBond");
}

// ZeroCouponBond class test
TEST(ZeroCouponBond, ThrowsOnInvalidNotional) {
  EXPECT_THROW(ZeroCouponBond("Z", 0.0, 5.0), std::invalid_argument);
}

TEST(ZeroCouponBond,ThrowsOnInvalidMaturity) {
  EXPECT_THROW(ZeroCouponBond("A", 4.0, -5), std::invalid_argument);
}

// FixedRateBond class test
TEST(FixedRateBond, ValidConstructionStoresValues) {
  FixedRateBond bond("C", 4.0, 2.0, 1.0, 2);

  EXPECT_DOUBLE_EQ(bond.getNotional(), 4.0);
  EXPECT_DOUBLE_EQ(bond.getCouponRate(), 2.0);
  EXPECT_EQ(bond.getFrequency(), 2);
  EXPECT_DOUBLE_EQ(bond.maturity(), 1.0);
  EXPECT_EQ(bond.type(), "FixedRateBond");
}

TEST(FixedRateBond, ThrowsOnInvalidFrequency) {
  EXPECT_NO_THROW(FixedRateBond("C", 4.0, 2.0, 1.0, 1));
  EXPECT_NO_THROW(FixedRateBond("C", 4.0, 2.0, 1.0, 2));
  EXPECT_NO_THROW(FixedRateBond("C", 4.0, 2.0, 1.0, 4));
  EXPECT_NO_THROW(FixedRateBond("C", 4.0, 2.0, 1.0, 12));
  EXPECT_THROW(FixedRateBond("C", 4.0, 2.0, 1.0, 3), std::invalid_argument);
}

TEST(FixedRateBond, CouponAmount) {
  FixedRateBond bond("D", 1000, 0.05, 5.0, 2);
  EXPECT_DOUBLE_EQ(bond.couponAmount(), 25);
}

TEST(FixedRateBond, PaymentTimes) {
  FixedRateBond bond("A", 2.0, 10, 2, 2);

  std::vector<double> expected = {0.5, 1.0, 1.5, 2.0};
  EXPECT_EQ(bond.paymentTimes(), expected);
}

// EuropeanOption class test
TEST(EuropeanOption, ValidConstructionStoresValues) {
  EuropeanOption europeanOption("OPT-1", "AAPL", 250.0, 1.0, OptionType::Call);

  EXPECT_EQ(europeanOption.getUnderlying(), "AAPL");
  EXPECT_DOUBLE_EQ(europeanOption.getStrike(), 250.0);
  EXPECT_DOUBLE_EQ(europeanOption.maturity(), 1.0);
  EXPECT_EQ(europeanOption.getOptionType(), OptionType::Call);
}

TEST(EuropeanOption, ThrowsOnInvalidInputs) {
   EXPECT_THROW(EuropeanOption("OPT-1", "", 1.0, 2.0, OptionType::Put), std::invalid_argument);
   EXPECT_THROW(EuropeanOption("OPT-1", "AAPL", -1.0, 2.0, OptionType::Put), std::invalid_argument);
   EXPECT_THROW(EuropeanOption("OPT-1", "AAPL", 1.0, -2.0, OptionType::Put), std::invalid_argument);
}

// Instrument class test
TEST(Instrument, EmptyIdThrows) {
  EXPECT_THROW(EuropeanOption("", "AAPL", 250.0, 2.0, OptionType::Put), std::invalid_argument);
}

TEST(Instrument, Polymorphism) {
  std::vector<std::unique_ptr<Instrument>> instruments;
  instruments.reserve(3);

  instruments.push_back(std::make_unique<ZeroCouponBond>("ZCB-1", 1000.0, 5.0));
  instruments.push_back(std::make_unique<FixedRateBond>("FRB-1", 1000.0, 0.05, 2.0, 2));
  instruments.push_back(std::make_unique<EuropeanOption>("OPT-1", "AAPL", 250.0, 1.0, OptionType::Call));

  std::vector<std::string_view> expected = {"ZeroCouponBond", "FixedRateBond", "EuropeanOption"};
  
  std::vector<std::string_view> actual;
  actual.reserve(expected.size());

  for(const auto& instrument: instruments) {
    actual.push_back(instrument->type());
  }

  EXPECT_EQ(actual, expected);
}