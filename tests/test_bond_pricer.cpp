#include <gtest/gtest.h>

#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <quantrisk/pricing/BondPricer.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>
#include <quantrisk/pricing/FixedRateBond.hpp>
#include <quantrisk/pricing/ZeroCouponBond.hpp>

#include <cmath>
#include <stdexcept>

using namespace quantrisk;

namespace
{
  MarketData makeFlatMarket()
  {
    return MarketData(YieldCurve({1.0, 5.0}, {0.04, 0.04}));
  }

  constexpr double kTolerance = 1e-9;
}

TEST(BondPricer, PricesZeroCouponBond)
{
  MarketData market = makeFlatMarket();
  BondPricer pricer;
  ZeroCouponBond bond("ZCB-1", 1000.0, 5.0);

  double expected = 1000.0 * std::exp(-0.04 * 5.0);

  EXPECT_NEAR(pricer.price(bond, market), expected, kTolerance);
}

TEST(BondPricer, PricesFixedRateBond)
{
  MarketData market = makeFlatMarket();
  BondPricer pricer;

  FixedRateBond bond("FRB-1", 1000.0, 0.05, 2.0, 2);

  double expected = 25.0 * std::exp(-0.04 * 0.5)
                  + 25.0 * std::exp(-0.04 * 1.0)
                  + 25.0 * std::exp(-0.04 * 1.5)
                  + 25.0 * std::exp(-0.04 * 2.0)
                  + 1000.0 * std::exp(-0.04 * 2.0);

  EXPECT_NEAR(pricer.price(bond, market), expected, kTolerance);
}

TEST(BondPricer, ZeroCouponFixedRateMatchesZeroCouponBond)
{
  MarketData market = makeFlatMarket();
  BondPricer pricer;

  ZeroCouponBond zcb("ZCB-1", 1000.0, 3.0);
  FixedRateBond frb("FRB-0", 1000.0, 0.0, 3.0, 1);

  EXPECT_NEAR(pricer.price(frb, market), pricer.price(zcb, market), kTolerance);
}

TEST(BondPricer, RejectsNonBondInstrument)
{
  MarketData market = makeFlatMarket();
  BondPricer pricer;
  EuropeanOption option("OPT-1", "AAPL", 250.0, 1.0, OptionType::Call);

  EXPECT_THROW(pricer.price(option, market), std::invalid_argument);
}

TEST(BondPricer, WorksThroughPricerInterface)
{
  MarketData market = makeFlatMarket();
  BondPricer bondPricer;
  const Pricer& pricer = bondPricer;
  ZeroCouponBond bond("ZCB-1", 1000.0, 5.0);

  EXPECT_NEAR(pricer.price(bond, market), 1000.0 * std::exp(-0.2), kTolerance);
}