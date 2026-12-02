#include <gtest/gtest.h>

#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <quantrisk/position/Portfolio.hpp>
#include <quantrisk/position/Trade.hpp>
#include <quantrisk/pricing/BlackScholesPricer.hpp>
#include <quantrisk/pricing/BondPricer.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>
#include <quantrisk/pricing/ZeroCouponBond.hpp>

#include <cmath>
#include <memory>
#include <stdexcept>

using namespace quantrisk;

namespace
{
  // Flat 5% curve, with AAPL at 100 and 20% volatility
  MarketData makeMarket()
  {
    MarketData market(YieldCurve({1.0, 5.0}, {0.05, 0.05}));
    market.setSpot("AAPL", 100.0);
    market.setVolatility("AAPL", 0.20);
    return market;
  }

  constexpr double kTolerance = 1e-9;
}

TEST(Portfolio, RejectsDuplicateTradeId)
{
  Portfolio portfolio;
  auto bond = std::make_shared<ZeroCouponBond>("ZCB-1", 1000.0, 5.0);

  portfolio.addTrade(Trade("T-1", bond, 10.0));

  EXPECT_THROW(portfolio.addTrade(Trade("T-1", bond, 5.0)), std::invalid_argument);
  EXPECT_EQ(portfolio.size(), 1u);
}

TEST(Portfolio, TotalValueOfMixedTrades)
{
  MarketData market = makeMarket();

  // Two trades share the same bond instrument (shared ownership)
  auto bond = std::make_shared<ZeroCouponBond>("ZCB-1", 1000.0, 5.0);
  auto call = std::make_shared<EuropeanOption>("OPT-1", "AAPL", 100.0, 1.0, OptionType::Call);

  Portfolio portfolio;
  portfolio.addTrade(Trade("T-1", bond, 10.0));   // long 10 bonds
  portfolio.addTrade(Trade("T-2", bond, 5.0));    // long 5 more of the same bond
  portfolio.addTrade(Trade("T-3", call, 100.0));  // long 100 calls

  // The portfolio picks the right pricer for each trade by itself
  double expected = 15.0 * BondPricer().price(*bond, market)
                  + 100.0 * BlackScholesPricer().price(*call, market);

  EXPECT_EQ(portfolio.size(), 3u);
  EXPECT_NEAR(portfolio.totalValue(market), expected, kTolerance);
}

TEST(Portfolio, ShortPositionReducesValue)
{
  MarketData market = makeMarket();
  auto bond = std::make_shared<ZeroCouponBond>("ZCB-1", 1000.0, 5.0);

  // Buying 10 and selling 10 of the same bond leaves a total value of 0
  Portfolio portfolio;
  portfolio.addTrade(Trade("LONG", bond, 10.0));
  portfolio.addTrade(Trade("SHORT", bond, -10.0));

  EXPECT_NEAR(portfolio.totalValue(market), 0.0, kTolerance);
}