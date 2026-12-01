#include <quantrisk/pricing/BlackScholesPricer.hpp>
#include <quantrisk/pricing/EuropeanOption.hpp>

#include <cmath>
#include <stdexcept>
#include <string>

namespace quantrisk
{
  namespace
  {
    double normalCdf(double x)
    {
      return 0.5 * std::erfc(-x / std::sqrt(2.0));
    }
  }

  double BlackScholesPricer::price(const Instrument& instrument, const MarketData& marketData) const
  {
    const auto* option = dynamic_cast<const EuropeanOption*>(&instrument);
    if (option == nullptr)
    {
      throw std::invalid_argument("BlackScholesPricer cannot price: " + std::string(instrument.type()));
    }

    const YieldCurve& curve = marketData.getYieldCurve();

    const double S = marketData.getSpot(option->getUnderlying());
    const double K = option->getStrike();
    const double T = option->maturity();
    const double sigma = marketData.getVolatility(option->getUnderlying());
    const double r = curve.rate(T);

    const double df = curve.discountFactor(T);
    const double sigmaSqrtT = sigma * std::sqrt(T);

    const double d1 = (std::log(S / K) + (r + 0.5 * sigma * sigma) * T) / sigmaSqrtT;
    const double d2 = d1 - sigmaSqrtT;

    if (option->getOptionType() == OptionType::Call)
    {
      return S * normalCdf(d1) - K * df * normalCdf(d2);
    }

    return K * df * normalCdf(-d2) - S * normalCdf(-d1);
  }
}