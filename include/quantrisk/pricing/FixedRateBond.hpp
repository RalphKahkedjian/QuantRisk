#pragma once

#include <quantrisk/pricing/Instrument.hpp>
#include <vector>

namespace quantrisk
{
  class FixedRateBond : public Instrument
  {
    private:
      double notional_;
      double couponRate_;
      double maturity_;
      int frequency_;
    
    public:
      FixedRateBond(std::string id, double notional, double couponRate, double maturity, int frequency);

      double getNotional() const;
      double getCouponRate() const;
      int getFrequency() const;

      double maturity() const override;
      std::string_view type() const override;
      double couponAmount() const;

      std::vector<double> paymentTimes() const;
  };
}