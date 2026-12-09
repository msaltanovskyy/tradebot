#include "headers/core_patterns.h"
#include "headers/morning_star.h"
#include <vector>

PatternsResult CorePatterns::executable(std::vector<MarketData> &data) {
  MorningStarPattern morning_star;
  morning_star.result(data);

  return {};
}
