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
