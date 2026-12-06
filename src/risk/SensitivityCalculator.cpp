#include <quantrisk/risk/SensitivityCalculator.hpp>
#include <stdexcept>

namespace quantrisk
{
  SensitivityCalculator::SensitivityCalculator(double spotBump, double volatilityBump, double rateBump) : spotBump_(spotBump), volatilityBump_(volatilityBump), rateBump_(rateBump) {
    if (spotBump_ <= 0 || volatilityBump_ <= 0 || rateBump_ <= 0) {
      throw std::invalid_argument("spotBump,volatilityBump, or rateBump must be freater than 0.");
    }
  }

  double SensitivityCalculator::delta(const EuropeanOption& option, const Pricer& pricer, const MarketData& marketData) const {
    const double S = marketData.getSpot(option.getUnderlying());
    const double h = S * spotBump_;

    MarketData up = marketData;
    MarketData down = marketData;

    up.setSpot(option.getUnderlying(), S+h);
    down.setSpot(option.getUnderlying(), S-h);
    
    return (pricer.price(option, up) - pricer.price(option, down)) / (2 * h);
  }

  double SensitivityCalculator::gamma(const EuropeanOption& option, const Pricer& pricer, const MarketData& marketData) const {
    const double S = marketData.getSpot(option.getUnderlying());
    const double h = S * spotBump_;

    double basePrice = pricer.price(option, marketData);

    MarketData up = marketData;
    MarketData down = marketData;

    up.setSpot(option.getUnderlying(), S+h);
    down.setSpot(option.getUnderlying(), S-h);

    return (pricer.price(option, up) - 2 * basePrice + pricer.price(option, down)) / ( h * h);
  }

  double SensitivityCalculator::vega(const EuropeanOption& option, const Pricer& pricer, const MarketData& marketData) const {
    const double sigma = marketData.getVolatility(option.getUnderlying());

    MarketData up = marketData;
    MarketData down = marketData;

    up.setVolatility(option.getUnderlying(), sigma + volatilityBump_);
    down.setVolatility(option.getUnderlying(), sigma - volatilityBump_);
    
    return (pricer.price(option, up) - pricer.price(option, down)) / (2 * volatilityBump_) * 0.01;
  }

  double SensitivityCalculator::dv01(const Instrument& instrument, const Pricer& pricer, const MarketData& marketData) const {
    const YieldCurve& curve = marketData.getYieldCurve();

    MarketData up = marketData;
    MarketData down = marketData;

    up.setYieldCurve(curve.shifted(rateBump_));
    down.setYieldCurve(curve.shifted(-rateBump_));

    return (pricer.price(instrument, down) - pricer.price(instrument, up)) / (2 * rateBump_) * 0.0001;
  }


}