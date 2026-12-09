#ifndef TRADEBOTV2_MORNING_STAR_H
#define TRADEBOTV2_MORNING_STAR_H

#include "../interfaces/IPattern.h"
#include <vector>

class MorningStarPattern : public IPattern {
public:
  MorningStarPattern() = default;
  ~MorningStarPattern() = default;
  void result(std::vector<MarketData> &data) const override;
};

#endif // TRADEBOTV2_MORNING_STAR_H
