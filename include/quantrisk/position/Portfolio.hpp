#pragma once

#include <quantrisk/position/Trade.hpp>
#include <quantrisk/pricing/BondPricer.hpp>
#include <quantrisk/pricing/BlackScholesPricer.hpp>
#include <quantrisk/marketdata/MarketData.hpp>

#include <vector>
#include <cstddef>

namespace quantrisk
{
  class Portfolio
  {
    private:
      std::vector<Trade> trades_;
      BondPricer bondPricer_;
      BlackScholesPricer blackScholesPricer_;
      const Pricer& pricerFor(const Instrument& instrument) const;
    
    public:
      void addTrade(Trade trade);
      std::size_t size() const;
      double totalValue(const MarketData& marketData) const;
  };
}
