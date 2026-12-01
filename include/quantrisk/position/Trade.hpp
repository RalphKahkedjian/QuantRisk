#pragma once

#include <string>
#include <memory>
#include <quantrisk/pricing/Instrument.hpp>
#include <quantrisk/pricing/Pricer.hpp>
#include <quantrisk/marketdata/MarketData.hpp>

namespace quantrisk
{
  class Trade
  {
    private:
      std::string id_;
      std::shared_ptr<const Instrument> instrument_;
      double qty_;

    public:
      Trade(std::string id, std::shared_ptr<const Instrument> instrument, double qty);
      
      const std::string& getId() const;

      double getQty() const;

      const Instrument& getInstrument() const;

      double marketValue(const Pricer& pricer, const MarketData& marketData) const;
  };
}