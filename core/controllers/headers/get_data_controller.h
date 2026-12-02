//
// Created by makson on 12/1/26.
//

#ifndef TRADEBOTV2_GETDATASCONTROLLER_H
#define TRADEBOTV2_GETDATASCONTROLLER_H
#include "../../../apis/structs/candles_data_futurs.h"
#include "../../../apis/structs/depth_data.h"
#include <vector>

struct DepthData;
struct CandlesDataFutures;

struct MarketData {
  std::vector<DepthData> depth_data;
  std::vector<std::vector<CandlesDataFutures>> candles_data_futures;
};

class GetDataController {

public:
  GetDataController();
  ~GetDataController();
  std::vector<MarketData> get_market_data();
};

#endif // TRADEBOTV2_GETDATASCONTROLLER_H
