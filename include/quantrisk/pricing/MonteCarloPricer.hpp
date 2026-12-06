#pragma once
#include <quantrisk/pricing/Pricer.hpp>
#include <cstddef>

namespace quantrisk
{
  class MonteCarloPricer: public Pricer
  {
    private:
      std::size_t numPaths_;
      unsigned int seed_;

    public:
      explicit MonteCarloPricer(std::size_t numPaths = 100000, unsigned int seed = 42);

      double price(const Instrument& instrument, const MarketData& marketData) const override;
  };
}