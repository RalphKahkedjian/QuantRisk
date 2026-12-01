#pragma once

#include <quantrisk/pricing/Instrument.hpp>
#include <quantrisk/marketdata/MarketData.hpp>

namespace quantrisk
{
  class Pricer
  {
    public:
      virtual ~Pricer() = default;
      virtual double price(const Instrument& instrument, const MarketData& marketData) const = 0;
  };
}