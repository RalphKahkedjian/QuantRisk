#pragma once
#include <quantrisk/pricing/Instrument.hpp>

namespace quantrisk
{
  enum class OptionType {
    Call,
    Put
  };

  class EuropeanOption: public Instrument
  {
    private:
      std::string underlying_;
      double strike_;
      double maturity_;
      OptionType optionType_;
    
    public:
      EuropeanOption(std::string id,std::string underlying, double strike, double maturity, OptionType optionType);

      const std::string& getUnderlying() const;

      double getStrike() const;

      OptionType getOptionType() const;
      double maturity() const override;

      std::string_view type() const override;
  };
}