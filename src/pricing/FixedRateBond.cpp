#include <quantrisk/pricing/FixedRateBond.hpp>
#include <stdexcept>
#include <utility>
#include <cmath>

namespace quantrisk
{
  FixedRateBond::FixedRateBond(std::string id, double notional, double couponRate, double maturity, int frequency)

  // Calling and initializing constructor
  : Instrument(std::move(id)), notional_(notional), couponRate_(couponRate), maturity_(maturity), frequency_(frequency) {
    if (notional_ <= 0)
      throw std::invalid_argument("Notional must be greater than 0.");

    if (couponRate_ < 0)
      throw std::invalid_argument("Coupon Rate must be greater than or equal to 0.");

    if (maturity_ <= 0)
      throw std::invalid_argument("Maturity must be greater than 0.");
    
    if (frequency_ != 1 && frequency_ != 2 && frequency_ != 4 && frequency_ != 12)
      throw std::invalid_argument("Frequency must be 1, 2, 4, or 12.");
  } 

  // calculate and return coupon amount
  double FixedRateBond::couponAmount() const {
    return notional_ * couponRate_ / frequency_;
  }

  // calculate and return payment times vector
  std::vector<double> FixedRateBond::paymentTimes() const {
    int count = static_cast<int>(std::round(maturity_ * frequency_));

    std::vector<double> payments;
    payments.reserve(count);

    for (int i = 1; i <= count; i++) {
      payments.push_back(static_cast<double>(i) / frequency_);
    }

    return payments;
  }

  // return maturity
   double FixedRateBond::maturity() const {
    return maturity_;
   }

   // return notional
    double FixedRateBond::getNotional() const {
      return notional_;
    }
  
    // return coupon rate
     double FixedRateBond::getCouponRate() const {
      return couponRate_; 
     }
    
    // return frequency
     int FixedRateBond::getFrequency() const {
        return frequency_;
     }

     std::string_view FixedRateBond::type() const {
      return "FixedRateBond";
     }
}