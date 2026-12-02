#pragma once

#include "Units.hpp"
#include <atomic>

namespace lob {
class MonoCounter {
  std::atomic<lob::OrderId> id_{0};

public:
  MonoCounter() = default;
  ~MonoCounter() = default;
  MonoCounter(MonoCounter &) = delete;
  MonoCounter &operator=(MonoCounter &) = delete;

  MonoCounter(MonoCounter &&) noexcept = delete;
  MonoCounter &operator=(MonoCounter &&) = delete;

  [[nodiscard]] lob::OrderId current() const noexcept {
    return id_.load(std::memory_order::relaxed);
  }

  [[nodiscard]] lob::OrderId next() noexcept {
    return id_.fetch_add(1, std::memory_order::relaxed) + 1;
  }
};
} // namespace lob
