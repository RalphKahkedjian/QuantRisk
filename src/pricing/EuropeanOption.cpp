#include <quantrisk/pricing/EuropeanOption.hpp>
#include <stdexcept>
#include <utility>

namespace quantrisk
{
  EuropeanOption::EuropeanOption(std::string id, std::string underlying, double strike, double maturity, OptionType optionType)
    : Instrument(std::move(id)), underlying_(std::move(underlying)), strike_(strike), maturity_(maturity), optionType_(optionType) {
      //Throw if underlying_ is empty, strike_ <= 0, or maturity_ <= 0.
      if (underlying_.empty()) {
        throw std::invalid_argument("Underlying cannot be empty.");
      }

      if (strike_ <= 0) {
        throw std::invalid_argument("Strike must be greater than 0.");
      }
    
      if (maturity_ <= 0) {
        throw std::invalid_argument("Maturity must be greater than 0.");
      }
    }

  const std::string& EuropeanOption::getUnderlying() const {
    return underlying_;
  }

  double EuropeanOption::getStrike() const {
    return strike_;
  }

  OptionType EuropeanOption::getOptionType() const {
    return optionType_;
  }

  double EuropeanOption::maturity() const {
    return maturity_;
  }

  std::string_view EuropeanOption::type() const {
    return "EuropeanOption";
  }
}