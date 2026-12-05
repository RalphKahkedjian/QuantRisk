#include <gtest/gtest.h>

#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <quantrisk/pricing/BlackScholesPricer.hpp>
#include <quantrisk/pricing/BondPricer.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>
#include <quantrisk/pricing/ZeroCouponBond.hpp>
#include <quantrisk/risk/SensitivityCalculator.hpp>

#include <cmath>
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

  double normalPdf(double x)
  {
    return std::exp(-0.5 * x * x) / std::sqrt(2.0 * M_PI);
  }

  double normalCdf(double x)
  {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
  }

  // d1 for the textbook case, used for the exact Black-Scholes Greeks
  const double kD1 = (std::log(100.0 / 100.0) + (0.05 + 0.5 * 0.2 * 0.2) * 1.0) / (0.2 * 1.0);
}

TEST(SensitivityCalculator, RejectsNonPositiveBumps)
{
  EXPECT_THROW(SensitivityCalculator(0.0, 0.01, 0.0001), std::invalid_argument);
  EXPECT_THROW(SensitivityCalculator(0.01, -0.01, 0.0001), std::invalid_argument);
  EXPECT_THROW(SensitivityCalculator(0.01, 0.01, 0.0), std::invalid_argument);
  EXPECT_NO_THROW(SensitivityCalculator());
}

TEST(SensitivityCalculator, OptionGreeksMatchBlackScholes)
{
  // Bump-and-reprice must agree with the exact closed-form Greeks
  MarketData market = makeMarket();
  BlackScholesPricer pricer;
  SensitivityCalculator calc;
  EuropeanOption call("OPT-1", "AAPL", 100.0, 1.0, OptionType::Call);

  double exactDelta = normalCdf(kD1);                        // ~0.6368
  double exactGamma = normalPdf(kD1) / (100.0 * 0.2 * 1.0);  // ~0.01876
  double exactVega = 100.0 * normalPdf(kD1) * 1.0 * 0.01;    // ~0.3752 per vol point

  EXPECT_NEAR(calc.delta(call, pricer, market), exactDelta, 1e-3);
  EXPECT_NEAR(calc.gamma(call, pricer, market), exactGamma, 1e-4);
  EXPECT_NEAR(calc.vega(call, pricer, market), exactVega, 1e-3);
}

TEST(SensitivityCalculator, BondDv01MatchesDuration)
{
  // For a zero-coupon bond, price = N * exp(-r * T), so dPrice/dr = -T * price.
  // A 1bp rise therefore loses T * price * 0.0001.
  MarketData market(YieldCurve({1.0, 5.0}, {0.04, 0.04}));
  BondPricer pricer;
  SensitivityCalculator calc;
  ZeroCouponBond bond("ZCB-1", 1000.0, 5.0);

  double price = 1000.0 * std::exp(-0.04 * 5.0);
  double exactDv01 = 5.0 * price * 0.0001;  // ~0.409

  EXPECT_NEAR(calc.dv01(bond, pricer, market), exactDv01, 1e-6);
  EXPECT_GT(calc.dv01(bond, pricer, market), 0.0);
}