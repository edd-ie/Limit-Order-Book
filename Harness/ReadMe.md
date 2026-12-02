# Replay Harness

## Flags

`--seed N` — seeds the PRNG that drives the generator. Same seed, same operation sequence, every time. If the harness doesn't get one it picks a random seed, but it prints whichever seed it used, so a failure you see once can always be reproduced on demand.

`--ops N` — how many operations to run.

`--check-every K` — how often to call check_invariants(). K=1 checks after every single operation, which gives maximum sensitivity but is O(n) per check, so a million operations on a deep book turns quadratic. K=1000 makes long runs tractable at the cost of precision.

## Price Generation

**Task**: sample integer ticks within a ± 20 tick band around a slowly drifting mid-price without bids and asks ever crossing

### Shifted binomial

- _Natural clustering_: Unlike a uniform distribution, a binomial distribution with t = 40 and p = 0.5 produces values in [0, 40] with a mean of 20. Subtracting 20 centers it at 0 ([-20, +20]), clustering samples tightly near the mid-price while bounding the tails strictly at ± 20 ticks.
- _No crossed markets_: By generating a positive spread offset (or sampling bid/ask offsets relative to the mid) and clamping/ordering them around mid, bids will always stay strictly below asks.

## Operations

Cancel-heavy operation mix roughly (_weights tunable_):

- 50% resting add
- 20% crossing add
- 30% cancel, .Cancel targets drawn from your own std::vector<OrderId> of live orders, with swap-and-pop on death. Do not pick targets by iterating id*map* — unordered_map iteration order isn't stable across runs or platforms, which destroys seed reproducibility.

``
T aren't picked

- A small fraction of deliberately dead IDs to exercise the reject path.
  Occasional oversized aggressive orders to force multi-level walks and side exhaustion.
  IDs from a monotonic counter.

## Verification, three layers

check_invariants() after each operation — you already have it, and the optional<string> message is what makes failures diagnosable.
An independent oracle: the harness maintains its own OrderId → remaining quantity model, built purely from the reports the book hands back, and periodically asserts the two agree on ID set, quantities, and best bid/ask.
Conservation: total added == total filled + total cancelled + total still resting, across the whole run.

## Practicalities

The invariant check is O(n), so checking every op for 1M ops is O(n²). Make the cadence a flag — every op for short runs, every K for soak runs.
Print the seed at startup, accept it as an argument. On failure report seed + operation index + the invariant message, then bisect the op log to a minimal repro and promote it to a permanent unit test.
Collect statistics to prove the generator is actually exercising things: fill rate, cancel-reject rate, max live tombstones, max levels per side, deepest price walk, fraction of adds that crossed. If walk depth is always 1, your price band is too wide.
Wire a few short fixed-seed runs into CTest so regressions get caught automatically.

## The payoff lands in Stage 4: the same harness becomes your differential tester, running identical seeds through v1 and v2 and asserting identical trade reports and final book state.

Before coding, the question worth sitting with is the one from last time: what does your oracle need to know that the reports don't tell it? (Hint: add never directly says whether a remainder rested — you infer it from requested minus total fulfilled, and if that inference ever disagrees with contains(id), you've found something.)

Also — how did the Google interviews go?
