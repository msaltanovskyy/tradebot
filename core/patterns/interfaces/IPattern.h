#ifndef TRADEBOTV2_IPATTERN
#define TRADEBOTV2_IPATTERN

#include "../../models/market_data.h"

/*TODO:
 * 1.Bullishe:
 * -Hammer
 * -ReverseHammer
 * -Bul Enfullung
 * -Three soliders
 * -Piercing
 * -Morning star
 * 2.Bearisch
 *  Bear Enfullung */

class IPattern {
public:
  IPattern() = default;
  virtual ~IPattern() = default;
  virtual void result(MarketData &data) const = 0;
};

#endif // !TRADEBOTV2_IPATTERN
