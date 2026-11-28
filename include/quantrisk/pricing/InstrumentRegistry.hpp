#pragma once

#include <quantrisk/pricing/Instrument.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <cstddef>

namespace quantrisk
{
  class InstrumentRegistry
  {
    private:
      std::unordered_map<std::string,     std::unique_ptr<Instrument>> byId_;
      
      std::vector<const Instrument*> byMaturity_;
    
    public:
      void add(std::unique_ptr<Instrument> instrument);

      const Instrument* find(const std::string& id) const;
      
      bool remove(const std::string& id);

      std::size_t size() const;

      std::vector<const Instrument*> maturingBefore(double t) const;

      const std::vector<const Instrument*>& sortedByMaturity() const;
  };
}