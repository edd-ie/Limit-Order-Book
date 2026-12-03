#include "Replay.hpp"
#include "Units.hpp"
#include <algorithm>

RepayHarness::RepayHarness(std::uint64_t seed, lob::Price initial_anchor_price_,
                           lob::Price half_band, FlowWeights weights)
    : RNG_(seed), half_band_(half_band), anchor_price_(initial_anchor_price_),
      weights_(weights), price_offset_dist_(half_band_, 0.35), drift_dist_(0.5),
      side_dist_(0.5), is_sweep_dist_(weights.oversized_cross_prob),
      normal_qty_dist_(1, 50), sweep_qty_dist_(200, 1000),
      action_dist_({weights.add_rest, weights.add_cross, weights.cancel}) {}

HarnessEvent RepayHarness::next(std::optional<lob::Price> best_bid,
                                std::optional<lob::Price> best_ask) noexcept {
  lob::Price ref_price = anchor_price_;

  if (best_bid.has_value() && best_ask.has_value()) {
    ref_price = (*best_ask + *best_bid) / 2;
    anchor_price_ = ref_price;
  } else {
    lob::Price step = drift_dist_(RNG_) ? 1 : -1;
    anchor_price_ = std::max(half_band_ + 1, anchor_price_ + step);
    ref_price = anchor_price_;
  }

  lob::Price tick_offset = price_offset_dist_(RNG_) - half_band_;
  lob::Price order_price = std::max<lob::Price>(1, ref_price + tick_offset);

  return HarnessEvent{.action = ActionType::AddRest,
                      .side =
                          side_dist_(RNG_) ? lob::Side::Buy : lob::Side::Sell,
                      .price = order_price,
                      .quantity = normal_qty_dist_(RNG_),
                      .cancel_order_id = 0};
}
