#include <quantrisk/risk/VaRCalculator.hpp>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace quantrisk
{
  VaRCalculator::VaRCalculator(double confidence):
    confidence_(confidence) {
      if (confidence_ <= 0 || confidence_ >= 1) {
        throw std::invalid_argument("Confidence must be between 0 and 1");
      }
    }

  std::vector<double> VaRCalculator::scenarioPnL(const Portfolio& portfolio, const MarketData& base, const std::vector<MarketData>& scenarios) const {
    double baseValue = portfolio.totalValue(base);
    std::vector<double> result;
    result.reserve(scenarios.size());

    for(const MarketData& scenario: scenarios) {
      result.push_back(portfolio.totalValue(scenario) - baseValue);
    }

    return result;
  }

  double VaRCalculator::fromPnL(std::vector<double> pnl) const {
    if (pnl.empty()) {
      throw std::invalid_argument("Profits & loss cannot be empty.");
    }

    std::size_t numberOfPnls = pnl.size();
    double raw = (1 - confidence_) * numberOfPnls;
    std::size_t k = static_cast<std::size_t>(std::floor(raw + 1e-9));
    
    if (k > pnl.size() - 1) {
      k = pnl.size() - 1;
    }

    std::nth_element(pnl.begin(), pnl.begin() + k, pnl.end());
    
    double result = -(pnl[k]);
    return result;
  }

  double VaRCalculator::compute(const Portfolio& portfolio, const MarketData& base, const std::vector<MarketData>& scenarios) const {
    return fromPnL(scenarioPnL(portfolio, base, scenarios));
  }

}