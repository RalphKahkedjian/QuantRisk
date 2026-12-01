#pragma once

#include <quantrisk/pricing/Pricer.hpp>
#include <quantrisk/pricing/Instrument.hpp>
#include <quantrisk/marketdata/MarketData.hpp>

namespace quantrisk
{
  class BondPricer: public Pricer
  {
    public:
      double price(const Instrument& instrument, const MarketData& marketData) const override;
  };
}