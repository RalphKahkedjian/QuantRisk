#include <quantrisk/pricing/BondPricer.hpp>
#include <quantrisk/pricing/ZeroCouponBond.hpp>
#include <quantrisk/pricing/FixedRateBond.hpp>

#include <stdexcept>
#include <string>

namespace quantrisk
{
  double BondPricer::price(const Instrument& instrument, const MarketData& marketData) const
  {
    const YieldCurve& curve = marketData.getYieldCurve();

    const auto* zcb = dynamic_cast<const ZeroCouponBond*>(&instrument);
    if (zcb != nullptr)
    {
      return zcb->getNotional() * curve.discountFactor(zcb->maturity());
    }

    const auto* frb = dynamic_cast<const FixedRateBond*>(&instrument);
    if (frb != nullptr)
    {
      double total = 0.0;

      for (double t : frb->paymentTimes())
      {
        total += frb->couponAmount() * curve.discountFactor(t);
      }

      total += frb->getNotional() * curve.discountFactor(frb->maturity());
      return total;
    }

    throw std::invalid_argument("BondPricer cannot price: " + std::string(instrument.type()));
  }
}