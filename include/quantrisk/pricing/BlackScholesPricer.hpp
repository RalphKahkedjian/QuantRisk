#pragma once

#include <quantrisk/pricing/Pricer.hpp>

namespace quantrisk
{
  class BlackScholesPricer: public Pricer
  {
    public:
      double price(const Instrument& instrument, const MarketData& marketData) const override;
  };
}