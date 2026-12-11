#ifndef TRADEBOTV2_HAMMER
#define TRADEBOTV2_HAMMER
#include "../interfaces/IPattern.h"
#include <vector>

class Hammer : IPattern {
public:
  Hammer();
  ~Hammer();

  void result(std::vector<MarketData> &data);
};

#endif // !TRADEBOTV2_HAMMER
