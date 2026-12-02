#include <gtest/gtest.h>

#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <quantrisk/position/Portfolio.hpp>
#include <quantrisk/position/Trade.hpp>
#include <quantrisk/pricing/BondPricer.hpp>
#include <quantrisk/pricing/ZeroCouponBond.hpp>
#include <quantrisk/risk/VaRCalculator.hpp>

#include <memory>
#include <stdexcept>
#include <vector>

using namespace quantrisk;

TEST(VaRCalculator, RejectsInvalidConfidenceAndEmptyPnL)
{
  EXPECT_THROW(VaRCalculator(0.0), std::invalid_argument);
  EXPECT_THROW(VaRCalculator(1.0), std::invalid_argument);
  EXPECT_THROW(VaRCalculator(-0.5), std::invalid_argument);

  VaRCalculator var(0.95);
  EXPECT_THROW(var.fromPnL({}), std::invalid_argument);
}

TEST(VaRCalculator, FromPnLPicksTheRightRank)
{
  std::vector<double> pnl = {10, -60, 0, -20, 50, -10, -40, 20, -5, 30};

  EXPECT_DOUBLE_EQ(VaRCalculator(0.90).fromPnL(pnl), 40.0);

  std::vector<double> hundred;
  for (int i = 1; i <= 100; ++i)
  {
    hundred.push_back(-static_cast<double>((i * 37) % 100 + 1));
  }
  EXPECT_DOUBLE_EQ(VaRCalculator(0.95).fromPnL(hundred), 95.0);
}

TEST(VaRCalculator, ComputeFromScenarios)
{
  auto bond = std::make_shared<ZeroCouponBond>("ZCB-1", 1000.0, 5.0);
  Portfolio portfolio;
  portfolio.addTrade(Trade("T-1", bond, 10.0));

  // Today: flat 4% curve
  MarketData base(YieldCurve({1.0, 5.0}, {0.04, 0.04}));

  std::vector<MarketData> scenarios;
  for (int i = -5; i <= 4; ++i)
  {
    double r = 0.04 + i * 0.001;
    scenarios.emplace_back(YieldCurve({1.0, 5.0}, {r, r}));
  }

  VaRCalculator var(0.90);

  BondPricer pricer;
  double baseValue = 10.0 * pricer.price(*bond, base);
  double secondWorst = 10.0 * pricer.price(*bond, scenarios[8]) - baseValue;  // +0.3% scenario

  std::vector<double> pnl = var.scenarioPnL(portfolio, base, scenarios);
  ASSERT_EQ(pnl.size(), scenarios.size());

  EXPECT_NEAR(var.compute(portfolio, base, scenarios), -secondWorst, 1e-9);
  EXPECT_GT(var.compute(portfolio, base, scenarios), 0.0);
}