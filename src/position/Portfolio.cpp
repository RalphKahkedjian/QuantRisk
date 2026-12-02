#include <quantrisk/position/Portfolio.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>
#include <stdexcept>
#include <utility>

namespace quantrisk
{
  const Pricer& Portfolio::pricerFor(const Instrument& instrument) const {
    const auto* eptr = dynamic_cast<const EuropeanOption*>(&instrument);
    if (eptr != nullptr) {
      return blackScholesPricer_;
    }

    return bondPricer_;
  }

  void Portfolio::addTrade(Trade trade) {
    for (const auto& existing: trades_) {
      if (existing.getId() == trade.getId()) {
        throw std::invalid_argument("Trade already exists: " + existing.getId());
      }
    }
    trades_.push_back(std::move(trade));
  }

  std::size_t Portfolio::size() const {
    return trades_.size();
  }

  double Portfolio::totalValue(const MarketData& marketData) const {
    double total = 0.0;
    for (const auto& existing: trades_) {
      const Pricer& pricer = pricerFor(existing.getInstrument());
      total += existing.marketValue(pricer, marketData);
    }

    return total;
  }
}