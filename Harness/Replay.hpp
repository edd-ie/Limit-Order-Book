#pragma once

#include "PriceLevel.hpp"
#include "Units.hpp"
#include <optional>
#include <random>

enum class ActionType { Cancel, AddRest, AddCross };

struct HarnessEvent {
  ActionType action;
  lob::Side side;               // Ignored for Cancel
  lob::PriceLevel price;        // Ignored for Cancel
  lob::Quantity quantity;       // Ignored for Cancel
  lob::OrderId cancel_order_id; // valid for cancel only
};

struct FlowWeights {
  double add_rest = 50.0;
  double add_cross = 20.0;
  double cancel = 30.0;
  double oversized_cross_prob =
      0.15; // 15% of crossing orders are multi-level sweeps
};

class RepayHarness {
  std::mt19937 RNG_;
  lob::Price half_band_;
  lob::Price anchor_price_;
  FlowWeights weights_;
  std::binomial_distribution<lob::Price> price_offset_dist_;
  std::bernoulli_distribution drift_dist_;
  std::bernoulli_distribution side_dist_;
  std::bernoulli_distribution is_sweep_dist_;
  std::uniform_int_distribution<lob::Quantity> normal_qty_dist_;
  std::uniform_int_distribution<lob::Quantity> sweep_qty_dist_;
  std::discrete_distribution<int> action_dist_;

public:
  RepayHarness(std::uint64_t seed, lob::Price initial_anchor_price_,
               lob::Price half_band = 20, FlowWeights weights = {});

  ~RepayHarness() = default;

  RepayHarness(RepayHarness &) = delete;
  RepayHarness &operator=(RepayHarness &) = delete;

  RepayHarness(RepayHarness &&) noexcept = default;
  RepayHarness &operator=(RepayHarness &&) noexcept = default;

  [[nodiscard]] HarnessEvent next(std::optional<lob::Price> best_bid,
                                  std::optional<lob::Price> best_ask) noexcept;
};