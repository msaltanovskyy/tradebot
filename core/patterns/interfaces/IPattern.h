#ifndef TRADEBOTV2_IPATTERN
#define TRADEBOTV2_IPATTERN

#include "../../controllers/headers/get_data_controller.h"
#include <vector>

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
  IPattern();
  ~IPattern() = default;
  virtual void result(std::vector<MarketData> &data, int candles) const = 0;
  virtual void result(std::vector<MarketData> &data) const = 0;
};

#endif // !TRADEBOTV2_IPATTERN
