#ifndef TRADEBOTV2_MARKET_DATA_H
#define TRADEBOTV2_MARKET_DATA_H
#include "../../apis/structs/candle_data.h"
#include "../../apis/structs/depth_data.h"
#include <string>
#include <vector>

struct Candle {
  std::string timeframes;
  std::vector<CandleData> data;
};

struct MarketData {
  DepthData depth_data;
  std::vector<Candle> candle_data;
};

#endif /* ifndef TRADEBOTV2_MARKET_DATA_H*/
