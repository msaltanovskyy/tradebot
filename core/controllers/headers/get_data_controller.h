#ifndef TRADEBOTV2_GETDATASCONTROLLER_H
#define TRADEBOTV2_GETDATASCONTROLLER_H

#include "../../models/market_data.h"
#include <array>
#include <string>
struct Config {
  std::string market;
  std::array<std::string, 4> timeframes;
  std::string hostname;
  std::string route_candle;
  std::string route_depth;
  int limit_candles;
  int limit_depth;
};

class GetDataController {

public:
  GetDataController();
  ~GetDataController();
  std::vector<MarketData> get_market_data();
  Config get_config();
};

#endif // TRADEBOTV2_GETDATASCONTROLLER_H
