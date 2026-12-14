#ifndef TRADEBOTV2_REVERSE_HAMMER_H
#define TRADEBOTV2_REVERSE_HAMMER_H

#include "../../models/market_data.h"
#include "../interfaces/IPattern.h"

class ReverseHammer : public IPattern {
public:
  ~ReverseHammer() = default;
  ReverseHammer() = default;
  void result(MarketData &data) const override;
};

#endif /* ifndef TRADEBOTV2_REVERSE_HAMMER_H */
