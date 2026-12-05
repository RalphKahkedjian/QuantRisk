#pragma once

#include <vector>

namespace quantrisk
{
  class YieldCurve
  {
    private:
      std::vector<double> tenors_;
      std::vector<double> rates_;
    
    public:
      YieldCurve(std::vector<double> tenors, std::vector<double> rates);

      double rate(double t) const;
      double discountFactor(double t) const;

      YieldCurve shifted(double bump) const;

      const std::vector<double>& getTenors() const;
      const std::vector<double>& getRates() const;
  };
}