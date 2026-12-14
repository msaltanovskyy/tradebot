#include "headers/core_patterns.h"
#include "headers/morning_star.h"

PatternsResult CorePatterns::executable(MarketData &data) {
  MorningStarPattern morning_star;
  morning_star.result(data);

  return {};
}
