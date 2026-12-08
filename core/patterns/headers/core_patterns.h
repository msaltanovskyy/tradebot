#ifndef TRADEBOTV2_COREPATTERNS
#define TRADEBOTV2_COREPATTERNS

#include "../../controllers/headers/get_data_controller.h"
#include <vector>
struct PatternsResult {};

class CorePatterns {
public:
  CorePatterns() = default;
  ~CorePatterns() = default;

  PatternsResult executable(std::vector<MarketData> &data);
};

#endif // !TRADEBOTV2_COREPATTERNS
