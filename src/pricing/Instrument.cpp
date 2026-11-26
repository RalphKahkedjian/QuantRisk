#include <quantrisk/pricing/Instrument.hpp>

#include <stdexcept>
#include <utility>

namespace quantrisk
{
  Instrument::Instrument(std::string id):
    id_(std::move(id)) {
      if (id_.empty()) {
        throw std::invalid_argument("ID cannot be empty.");
      }
    }

    const std::string& Instrument::getId() const {
      return id_;
    }
}