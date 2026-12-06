#include <gtest/gtest.h>

#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <quantrisk/pricing/BlackScholesPricer.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>
#include <quantrisk/pricing/MonteCarloPricer.hpp>
#include <quantrisk/pricing/ZeroCouponBond.hpp>

#include <stdexcept>

using namespace quantrisk;

namespace
{
  // Textbook case: S = 100, K = 100, T = 1, sigma = 20%, flat r = 5%
  MarketData makeMarket()
  {
    MarketData market(YieldCurve({1.0, 5.0}, {0.05, 0.05}));
    market.setSpot("AAPL", 100.0);
    market.setVolatility("AAPL", 0.20);
    return market;
  }
}

TEST(MonteCarloPricer, RejectsZeroPathsAndNonOptions)
{
  EXPECT_THROW(MonteCarloPricer(0), std::invalid_argument);

  MarketData market = makeMarket();
  MonteCarloPricer pricer;
  ZeroCouponBond bond("ZCB-1", 1000.0, 5.0);

  EXPECT_THROW(pricer.price(bond, market), std::invalid_argument);
}

TEST(MonteCarloPricer, ConvergesToBlackScholes)
{
  // With 100,000 paths the simulated price should land within about 1%
  // of the exact Black-Scholes price (call ~10.45, put ~5.57).
  MarketData market = makeMarket();
  MonteCarloPricer monteCarlo;
  BlackScholesPricer blackScholes;

  EuropeanOption call("C-1", "AAPL", 100.0, 1.0, OptionType::Call);
  EuropeanOption put("P-1", "AAPL", 100.0, 1.0, OptionType::Put);

  EXPECT_NEAR(monteCarlo.price(call, market), blackScholes.price(call, market), 0.1);
  EXPECT_NEAR(monteCarlo.price(put, market), blackScholes.price(put, market), 0.1);
}

TEST(MonteCarloPricer, SameSeedGivesSameResult)
{
  // A fixed seed makes the simulation reproducible; a different seed
  // gives a slightly different estimate.
  MarketData market = makeMarket();
  EuropeanOption call("C-1", "AAPL", 100.0, 1.0, OptionType::Call);

  MonteCarloPricer first(50000, 7);
  MonteCarloPricer second(50000, 7);
  MonteCarloPricer other(50000, 8);

  EXPECT_DOUBLE_EQ(first.price(call, market), second.price(call, market));
  EXPECT_NE(first.price(call, market), other.price(call, market));
}