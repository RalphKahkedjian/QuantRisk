#pragma once

#include <string>
#include <string_view>

namespace quantrisk
{
  class Instrument
  {
    private:
      std::string id_;

    protected:
      explicit Instrument(std::string id);
      
    public:
      // Destructor
      virtual ~Instrument() = default;
      // Get Id
      const std::string& getId() const;
      // Calculate maturity
      virtual double maturity() const = 0;
      virtual std::string_view type() const = 0;
  };
}