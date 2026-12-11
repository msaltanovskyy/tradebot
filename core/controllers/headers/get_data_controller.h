#ifndef TRADEBOTV2_GETDATASCONTROLLER_H
#define TRADEBOTV2_GETDATASCONTROLLER_H
#include "../../../apis/structs/candles_data_futurs.h"
#include "../../../apis/structs/depth_data.h"
#include <array>
#include <vector>

struct DepthData;
struct CandlesDataFutures;

struct Candle {
  std::string timeframes;
  std::vector<CandlesDataFuturesApiDto> data;
};

struct MarketData {
  DepthData depth_data;
  std::vector<Candle> candle_data;
};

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
