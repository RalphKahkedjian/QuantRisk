#include <quantrisk/pricing/ZeroCouponBond.hpp>
#include <stdexcept>
#include <utility>

namespace quantrisk
{
  ZeroCouponBond::ZeroCouponBond(std::string id, double notional, double maturity)
    :Instrument(std::move(id)), notional_(notional), maturity_(maturity)
    {
      if (notional_ <= 0) {
        throw std::invalid_argument("Notional must be greater than 0.");
      }

      if (maturity_ <= 0) {
        throw std::invalid_argument("Maturity must be greater than 0.");
      }
    }

  double ZeroCouponBond::getNotional() const {
    return notional_;
  }

  double ZeroCouponBond::maturity() const {
    return maturity_;
  }

  std::string_view ZeroCouponBond::type() const {
    return "ZeroCouponBond";
  }
}