#ifndef TRADEBOTV2_EMA_H
#define TRADEBOTV2_EMA_H

#include "../../models/market_data.h"
#include <cstddef>

class EmaIndicator {
public:
  EmaIndicator() = default;
  ~EmaIndicator() = default;

  double result(size_t period, MarketData &data);
};

#endif /* ifndef TRADEBOTV2_EMA_H*/
