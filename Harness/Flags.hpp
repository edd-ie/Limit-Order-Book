#pragma once

#include <charconv>
#include <cstdint>
#include <optional>
#include <print>
#include <random>
#include <span>
#include <string_view>

struct Config {
  std::uint64_t seed = 0;
  std::size_t ops = 10'000;      // Default: sensible smoke test size
  std::size_t check_every = 100; // Default: balanced invariant check
};

// Helper to safely parse positive integers from string_view
template <typename T> std::optional<T> parse_uint(std::string_view sv) {
  T value{};
  auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), value);
  // Ensure the entire string was consumed and no overflow/error occurred
  if (ec != std::errc{} || ptr != sv.data() + sv.size()) {
    return std::nullopt;
  }
  return value;
}

std::optional<Config> parse_args(std::span<const std::string_view> args) {
  Config cfg;
  bool has_seed = false;

  for (std::size_t i = 0; i < args.size(); ++i) {
    std::string_view flag = args[i];

    if (flag == "--help" || flag == "-h" || flag == "--h") {
      std::println("Usage: harness [--seed N] [--ops N] [--check-every K]");
      return std::nullopt;
    }

    // All remaining valid flags require a following value
    if (i + 1 >= args.size()) {
      std::println(stderr, "Error: Missing value for flag '{}'", flag);
      return std::nullopt;
    }

    std::string_view val_str = args[++i];

    if (flag == "--seed") {
      auto val = parse_uint<std::uint64_t>(val_str);
      if (!val) {
        std::println(stderr, "Error: Invalid --seed '{}'", val_str);
        return std::nullopt;
      }
      cfg.seed = *val;
      has_seed = true;
    } else if (flag == "--ops") {
      auto val = parse_uint<std::size_t>(val_str);
      if (!val || *val == 0) {
        std::println(stderr, "Error: --ops must be > 0 (got '{}')", val_str);
        return std::nullopt;
      }
      cfg.ops = *val;
    } else if (flag == "--check-every") {
      auto val = parse_uint<std::size_t>(val_str);
      if (!val || *val == 0) {
        std::println(stderr, "Error: --check-every must be > 0 (got '{}')",
                     val_str);
        return std::nullopt;
      }
      cfg.check_every = *val;
    } else {
      std::println(stderr, "Error: Unknown flag '{}'", flag);
      return std::nullopt;
    }
  }

  // Picks a random seed if the user didn't supply one
  if (!has_seed) {
    std::random_device rd;
    cfg.seed = (static_cast<std::uint64_t>(rd()) << 32) | rd();
  }

  return cfg;
}