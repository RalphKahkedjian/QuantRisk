#include <quantrisk/pricing/InstrumentRegistry.hpp>
#include <stdexcept>
#include <utility>

namespace quantrisk
{
  namespace
  {
      std::size_t lowerBoundByMaturity(const std::vector<const Instrument*>& v, double t) {
      std::size_t low = 0;
      std::size_t high = v.size();

      while(low < high) {
        std::size_t mid = low + (high-low) / 2;
        if (v[mid]->maturity() < t) {
          low = mid + 1;
        }
        else {
          high = mid;
        }
      }

      return low;
    }
  }
  void InstrumentRegistry::add(std::unique_ptr<Instrument> instrument) {
    if (instrument == nullptr) {
      throw std::invalid_argument("Instrument cannot be null.");
    }

    if (byId_.find(instrument->getId()) != byId_.end()) {
      throw std::invalid_argument("Instrument already exists");
    }

    const Instrument* raw = instrument.get();
    byId_[raw->getId()] = std::move(instrument);

    std::size_t index = lowerBoundByMaturity(byMaturity_, raw->maturity());
    byMaturity_.insert(byMaturity_.begin() + index, raw);
  }

  const Instrument* InstrumentRegistry::find(const std::string& id) const {
    auto it = byId_.find(id);
    if (it == byId_.end())
      return nullptr;

    return it->second.get();
  }

  bool InstrumentRegistry::remove(const std::string& id) {
    auto it = byId_.find(id);
    if (it == byId_.end()){
      return false;
    }

    const Instrument* raw = it->second.get();
    for (std::size_t i = 0; i < byMaturity_.size(); i++) {
      if (byMaturity_[i] == raw) {
        byMaturity_.erase(byMaturity_.begin() + i);
        break;
      }
    }

    byId_.erase(it);
    return true;
  }

  std::size_t InstrumentRegistry::size() const {
    // Avoids duplicates (unordered_map)
    return byId_.size();
  }
  
  const std::vector<const Instrument*>& InstrumentRegistry::sortedByMaturity() const {
    return byMaturity_;
  }

  std::vector<const Instrument*> InstrumentRegistry::maturingBefore(double t) const {
    std::size_t index = lowerBoundByMaturity(byMaturity_, t);
    std::vector<const Instrument*> result;
    result.reserve(index);
    for (std::size_t i = 0; i < index; i++) {
      result.push_back(byMaturity_[i]);
    }

    return result;
  }
}  
