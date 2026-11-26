#pragma once

#include <quantrisk/pricing/Instrument.hpp>

namespace quantrisk
{
  class ZeroCouponBond: public Instrument {
    private:
      double notional_;
      double maturity_;

    public:
      ZeroCouponBond(std::string id, double notional, double maturity);

      double getNotional() const;
      double maturity() const override;
      std::string_view type() const override;
  };
}