#include <quantrisk/marketdata/MarketData.hpp>
#include <stdexcept>
#include <utility>

namespace quantrisk
{
  MarketData::MarketData(YieldCurve curve)
  : curve_(std::move(curve)) {}

  const YieldCurve& MarketData::getYieldCurve() const {
    return curve_;
  }

  void MarketData::setSpot(std::string symbol, double price) {
    if (symbol.empty()) {
      throw std::invalid_argument("Symbol cannot be empty");
    }

    if (price <= 0) {
      throw std::invalid_argument("Price must be greater than 0");
    }

    spots_[std::move(symbol)] = price;
  }

  double MarketData::getSpot(const std::string& symbol) const {
    auto it = spots_.find(symbol);

    if (it == spots_.end()) {
      throw std::out_of_range("No spot price for " + symbol);
    }

    return it->second; 
  }

  void MarketData::setVolatility(std::string symbol, double vol) {
    if (symbol.empty()) {
      throw std::invalid_argument("Symbol cannot be empty");
    }

    if (vol <= 0) {
      throw std::invalid_argument("Volatility must be greater than 0.");
    }

    volatilities_[std::move(symbol)] = vol;
  }

  double MarketData::getVolatility(const std::string& symbol) const {
    auto it = volatilities_.find(symbol);

    if (it == volatilities_.end()) {
      throw std::out_of_range("No volatility found for " + symbol);
    }

    return it->second;
  }

  void MarketData::setYieldCurve(YieldCurve curve) {
    curve_ = std::move(curve);
  }
}