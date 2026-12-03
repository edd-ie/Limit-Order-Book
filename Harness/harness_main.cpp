#include "Flags.hpp"
#include "MonoCounter.hpp"
#include <cstdlib>

#include <optional>
#include <print>
#include <vector>

int main(int argc, char *argv[]) {
  const std::vector<std::string_view> args(argv + 1, argv + argc);

  std::optional<Config> cfg = parse_args(args);
  if (!cfg) {
    return EXIT_FAILURE;
  }

  std::println("Running harness | seed: {} | ops: {} | check-every: {}",
               cfg->seed, cfg->ops, cfg->check_every);

  std::mt19937 RNG(cfg->seed);
  lob::MonoCounter id_count{};
  std::println("{} -> {} = {}", id_count.current(), id_count.next(),
               id_count.current());

  return EXIT_SUCCESS;
}
