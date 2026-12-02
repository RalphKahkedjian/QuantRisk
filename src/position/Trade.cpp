#include <quantrisk/position/Trade.hpp>

#include <stdexcept>
#include <utility>

namespace quantrisk
{
  Trade::Trade(std::string id, std::shared_ptr<const Instrument> instrument, double qty) :
  id_(std::move(id)), instrument_(std::move(instrument)), qty_(qty) {
    
    if(id_.empty()) {
      throw std::invalid_argument("Id cannot be empty.");
    }

    if (instrument_ == nullptr) {
      throw std::invalid_argument("Instrument cannot be null.");
    }

    if (qty_ == 0){
      throw std::invalid_argument("Quantity cannot be 0.");
    }
  }

  const std::string& Trade::getId() const {
    return id_;
  }

  double Trade::getQty() const {
    return qty_;
  }

  const Instrument& Trade::getInstrument() const {
    return *instrument_;
  }

  double Trade::marketValue(const Pricer& pricer, const MarketData& marketData) const {
    return pricer.price(*instrument_, marketData) * qty_;
  }
}
