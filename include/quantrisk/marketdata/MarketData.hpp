#pragma once
#include <quantrisk/marketdata/YieldCurve.hpp>
#include <unordered_map>
#include <string>

namespace quantrisk
{
  class MarketData
  {
    private:
      YieldCurve curve_;
      std::unordered_map<std::string, double> spots_;
      std::unordered_map<std::string, double> volatilities_;
    
    public:
      explicit MarketData(YieldCurve curve);

      const YieldCurve& getYieldCurve() const;

      void setSpot(std::string symbol, double price);
      void setVolatility(std::string symbol, double vol);
      void setYieldCurve(YieldCurve curve);
      
      double getSpot(const std::string& symbol) const;
      double getVolatility(const std::string& symbol) const;
  };
}