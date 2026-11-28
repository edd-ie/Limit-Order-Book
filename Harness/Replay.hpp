#pragma once

#include <random>

class RepayHarness {
  std::mt19937 RNG_;
  std::binomial_distribution<int> price_dist_;

public:
  RepayHarness(std::uint64_t seed, int inital_mid);
};