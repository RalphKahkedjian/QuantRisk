#include <gtest/gtest.h>
#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <stdexcept>

using namespace quantrisk;

TEST(MarketData, SetAndGetSpot)
{
  YieldCurve yieldCurve({ 1.0, 5.0}, { 0.03, 0.04});
  MarketData marketData(yieldCurve);
  
  marketData.setSpot("AAPL", 230.0);
  EXPECT_DOUBLE_EQ(marketData.getSpot("AAPL"), 230);

  marketData.setSpot("AAPL", 245);
  EXPECT_DOUBLE_EQ(marketData.getSpot("AAPL"), 245);
}

TEST(MarketData, RejectsInvalidInput)
{
  YieldCurve yieldCurve({ 1.0, 5.0}, { 0.03, 0.04});
  MarketData marketData(yieldCurve);

  EXPECT_THROW(marketData.setSpot("", 230.0), std::invalid_argument);
  EXPECT_THROW(marketData.setSpot("AAPL", -5), std::invalid_argument);
  EXPECT_THROW(marketData.setSpot("AAPL", 0), std::invalid_argument);

  EXPECT_THROW(marketData.setVolatility("", 245), std::invalid_argument);
  EXPECT_THROW(marketData.setVolatility("AAPL", 0), std::invalid_argument);
}

TEST(MarketData, MissingDataThrows)
{
  YieldCurve yieldCurve({ 1.0, 5.0}, { 0.03, 0.04});
  MarketData marketData(yieldCurve);

  marketData.setSpot("AAPL", 230.0);
  EXPECT_THROW(marketData.getSpot("TSLA"), std::out_of_range);

  EXPECT_THROW(marketData.getVolatility("AAPL"), std::out_of_range);
}
