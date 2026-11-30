#include <gtest/gtest.h>

#include <quantrisk/marketdata/YieldCurve.hpp>

#include <cmath>
#include <stdexcept>
#include <vector>

using namespace quantrisk;

namespace
{
  // Shared test curve: 1y = 3.0%, 2y = 3.5%, 5y = 4.0%
  YieldCurve makeCurve()
  {
    return YieldCurve({1.0, 2.0, 5.0}, {0.03, 0.035, 0.04});
  }

  constexpr double kTolerance = 1e-12;
}

TEST(YieldCurve, ValidConstructionStoresValues)
{
  YieldCurve curve = makeCurve();

  std::vector<double> expectedTenors = {1.0, 2.0, 5.0};
  std::vector<double> expectedRates = {0.03, 0.035, 0.04};

  EXPECT_EQ(curve.getTenors(), expectedTenors);
  EXPECT_EQ(curve.getRates(), expectedRates);
}

TEST(YieldCurve, ConstructorRejectsInvalidInput)
{
  // Empty curve
  EXPECT_THROW(YieldCurve({}, {}), std::invalid_argument);

  // Different sizes
  EXPECT_THROW(YieldCurve({1.0, 2.0}, {0.03}), std::invalid_argument);

  // Tenor of zero or negative
  EXPECT_THROW(YieldCurve({0.0, 2.0}, {0.03, 0.035}), std::invalid_argument);
  EXPECT_THROW(YieldCurve({-1.0, 2.0}, {0.03, 0.035}), std::invalid_argument);

  // Not strictly increasing: out of order, and a duplicate
  EXPECT_THROW(YieldCurve({1.0, 3.0, 2.0}, {0.03, 0.035, 0.04}), std::invalid_argument);
  EXPECT_THROW(YieldCurve({1.0, 1.0, 2.0}, {0.03, 0.035, 0.04}), std::invalid_argument);
}

TEST(YieldCurve, RateAtPillars)
{
  YieldCurve curve = makeCurve();

  EXPECT_DOUBLE_EQ(curve.rate(1.0), 0.03);
  EXPECT_DOUBLE_EQ(curve.rate(2.0), 0.035);
  EXPECT_DOUBLE_EQ(curve.rate(5.0), 0.04);
}

TEST(YieldCurve, RateInterpolatesBetweenPillars)
{
  YieldCurve curve = makeCurve();

  // Halfway between 1y (3.0%) and 2y (3.5%)
  EXPECT_NEAR(curve.rate(1.5), 0.0325, kTolerance);

  // Halfway between 2y (3.5%) and 5y (4.0%)
  EXPECT_NEAR(curve.rate(3.5), 0.0375, kTolerance);

  // Two-thirds of the way from 2y to 5y
  EXPECT_NEAR(curve.rate(4.0), 0.035 + (2.0 / 3.0) * 0.005, kTolerance);
}

TEST(YieldCurve, RateFlatExtrapolation)
{
  YieldCurve curve = makeCurve();

  // Before the first pillar: first rate
  EXPECT_DOUBLE_EQ(curve.rate(0.0), 0.03);
  EXPECT_DOUBLE_EQ(curve.rate(0.5), 0.03);

  // After the last pillar: last rate
  EXPECT_DOUBLE_EQ(curve.rate(10.0), 0.04);
}

TEST(YieldCurve, RateRejectsNegativeTime)
{
  YieldCurve curve = makeCurve();

  EXPECT_THROW(curve.rate(-1.0), std::invalid_argument);
}

TEST(YieldCurve, SinglePillarCurveIsFlat)
{
  YieldCurve curve({2.0}, {0.05});

  EXPECT_DOUBLE_EQ(curve.rate(0.5), 0.05);
  EXPECT_DOUBLE_EQ(curve.rate(2.0), 0.05);
  EXPECT_DOUBLE_EQ(curve.rate(10.0), 0.05);
}

TEST(YieldCurve, DiscountFactor)
{
  YieldCurve curve = makeCurve();

  // $1 today is worth $1
  EXPECT_DOUBLE_EQ(curve.discountFactor(0.0), 1.0);

  // At a pillar: exp(-r * t)
  EXPECT_DOUBLE_EQ(curve.discountFactor(5.0), std::exp(-0.04 * 5.0));

  // Between pillars: uses the interpolated rate
  EXPECT_NEAR(curve.discountFactor(3.5), std::exp(-0.0375 * 3.5), kTolerance);
}

TEST(YieldCurve, DiscountFactorDecreasesWithTime)
{
  YieldCurve curve = makeCurve();

  // With positive rates, money further in the future is worth less today
  EXPECT_GT(curve.discountFactor(1.0), curve.discountFactor(2.0));
  EXPECT_GT(curve.discountFactor(2.0), curve.discountFactor(5.0));
  EXPECT_LT(curve.discountFactor(5.0), 1.0);
}