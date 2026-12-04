#ifndef TRADEBOTV2_GETDATASCONTROLLER_H
#define TRADEBOTV2_GETDATASCONTROLLER_H
#include "../../../apis/structs/candles_data_futurs.h"
#include "../../../apis/structs/depth_data.h"
#include <vector>

struct DepthData;
struct CandlesDataFutures;

struct Candle {
  std::string timeframes;
  std::vector<CandlesDataFutures> data;
};

struct MarketData {
  DepthData depth_data;
  std::vector<Candle> candle_data;
};

class GetDataController {

public:
  GetDataController();
  ~GetDataController();
  std::vector<MarketData> get_market_data();
};

#endif // TRADEBOTV2_GETDATASCONTROLLER_H
