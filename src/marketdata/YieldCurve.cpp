#include <quantrisk/marketdata/YieldCurve.hpp>
#include <stdexcept>
#include <utility>
#include <cstddef>
#include <cmath>

namespace quantrisk
{

  namespace 
  {
      std::size_t lowerBound(const std::vector<double>& a, double t) {
          std::size_t low = 0;
          std::size_t high = a.size();

          while (low < high) {
              std::size_t mid = low + (high - low) / 2;
              if (a[mid] >= t) {
                  high = mid;
              }
              else {
                  low = mid + 1;
              }
          }

          return low;
      }
  }
  
  YieldCurve::YieldCurve(std::vector<double> tenors, std::vector<double> rates)
    : tenors_(std::move(tenors)), rates_(std::move(rates)) {
      if (tenors_.empty()) {
        throw std::invalid_argument("Tenors cannot be empty");
      }

      if (tenors_.size() != rates_.size()) {
        throw std::invalid_argument("Tenors and rates should be the same size");
      }

      for(const auto& tenor: tenors_) {
        if (tenor <= 0){
          throw std::invalid_argument("Tenor must be greater than 0.");
        }
      }

      for (std::size_t i = 1; i < tenors_.size(); i++) {
        if (tenors_[i] <= tenors_[i-1]){
          throw std::invalid_argument("Tenors must be strictly increasing.");
        }
      }
    }

     double YieldCurve::rate(double t) const{
      if (t < 0) {
        throw std::invalid_argument("Time must be non-negative");
      }

      if (t < tenors_[0]){
        return rates_[0];
      }

      if (t >= tenors_.back()) {
        return rates_.back();
      }

      std::size_t index = lowerBound(tenors_, t);
      if (tenors_[index] == t) {
        return rates_[index];
      }

      double leftTenor = tenors_[index-1];
      double rightTenor = tenors_[index];

      double leftRate = rates_[index-1];
      double rightRate = rates_[index];

      double weight = (t - leftTenor) / (rightTenor - leftTenor);

      return leftRate + weight * (rightRate - leftRate);
     }

     double YieldCurve::discountFactor(double t) const
     {
        double r = rate(t);
        double result = std::exp(-r * t);
        return result;
     }

     const std::vector<double>& YieldCurve::getTenors() const {
      return tenors_;
     }

     const std::vector<double>& YieldCurve::getRates() const {
      return rates_;
     }

     YieldCurve YieldCurve::shifted(double bump) const {
      std::vector<double> rates = rates_;
      for (auto& rate: rates) {
        rate += bump;
      }

      return YieldCurve(tenors_, std::move(rates));
     }
}