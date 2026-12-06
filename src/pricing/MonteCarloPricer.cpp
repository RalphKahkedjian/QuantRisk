#include <quantrisk/pricing/EuropeanOption.hpp>
#include <quantrisk/pricing/MonteCarloPricer.hpp>
#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>
#include <string>

namespace quantrisk
{
  MonteCarloPricer::MonteCarloPricer(std::size_t numPaths, unsigned int seed):
  numPaths_(numPaths), seed_(seed) {
    if (numPaths_ == 0){
      throw std::invalid_argument("Number of paths cannot be 0.");
    }
  }

  double MonteCarloPricer::price(const Instrument& instrument, const MarketData& marketData) const {
    const auto* option = dynamic_cast<const EuropeanOption*>(&instrument);

    std::mt19937_64 generator(seed_);
    std::normal_distribution<double> distribution(0.0, 1.0);

    if (option == nullptr) {
      throw std::invalid_argument("MonteCarloPricer cannot price: " + std::string(instrument.type()));
    }

    const YieldCurve& curve = marketData.getYieldCurve();

    const double S = marketData.getSpot(option->getUnderlying());
    const double K = option->getStrike();
    const double T = option->maturity();
    const double sigma = marketData.getVolatility(option->getUnderlying());

    const double r = curve.rate(T);
    const double df = curve.discountFactor(T);

    const double drift = (r - 0.5 * (sigma*sigma)) * T;
    const double volT = sigma * std::sqrt(T);

    double sum = 0.0;
    OptionType optionType = option->getOptionType();
    for (std::size_t i = 0; i < numPaths_; i++) {
      double Z = distribution(generator);
      double ST = S * std::exp(drift + volT * Z);
      double payoff = (optionType == OptionType::Call ? std::max(ST - K, 0.0) : std::max(K - ST, 0.0));
      sum += payoff;
    }

    double numOfPaths = static_cast<double>(numPaths_);
    return (df * sum) / numOfPaths;
  }
}