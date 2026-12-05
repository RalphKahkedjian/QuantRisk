#pragma once 

#include <quantrisk/pricing/Instrument.hpp>
#include <quantrisk/marketdata/MarketData.hpp>
#include <quantrisk/pricing/Pricer.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>

namespace quantrisk
{
  class SensitivityCalculator
  {
    private:
      double spotBump_;
      double volatilityBump_;
      double rateBump_;
    
    public:
      explicit SensitivityCalculator(double spotBump = 0.01, double volatilityBump = 0.01, double rateBump = 0.0001);

      double delta(const EuropeanOption& option, const Pricer& pricer, const MarketData& marketData) const;

      double gamma(const EuropeanOption& option, const Pricer& pricer, const MarketData& marketData) const;

      double vega(const EuropeanOption& option, const Pricer& pricer, const MarketData& marketData) const;

      double dv01(const Instrument& instrument, const Pricer& pricer, const MarketData& marketData) const;
  };
}