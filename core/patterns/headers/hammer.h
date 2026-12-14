#ifndef TRADEBOTV2_HAMMER
#define TRADEBOTV2_HAMMER
#include "../interfaces/IPattern.h"

class HammerPattern : public IPattern {
public:
  HammerPattern() = default;
  ~HammerPattern() = default;

  void result(MarketData &data) const override;
};

#endif // !TRADEBOTV2_HAMMER
