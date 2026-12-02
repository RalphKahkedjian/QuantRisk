#pragma once

#include <quantrisk/position/Portfolio.hpp>
#include <quantrisk/marketdata/MarketData.hpp>

#include <vector>

namespace quantrisk
{
  class VaRCalculator
  {
    private:
      double confidence_;
    
    public:
      explicit VaRCalculator(double confidence);

      double fromPnL(std::vector<double> pnl) const;

      std::vector<double> scenarioPnL(const Portfolio& portfolio, const MarketData& base, const std::vector<MarketData>& scenarios) const;

      double compute(const Portfolio& portfolio, const MarketData& base, const std::vector<MarketData>& scenarios) const;
  };
}