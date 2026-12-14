#ifndef TRADEBOTV2_COREPATTERNS
#define TRADEBOTV2_COREPATTERNS
#include "../../models/market_data.h"
struct PatternsResult {};

class CorePatterns {
public:
  CorePatterns() = default;
  ~CorePatterns() = default;

  PatternsResult executable(MarketData &data);
};

#endif // !TRADEBOTV2_COREPATTERNS
