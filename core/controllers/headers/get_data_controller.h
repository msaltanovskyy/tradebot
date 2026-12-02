//
// Created by makson on 12/1/26.
//

#ifndef TRADEBOTV2_GETDATASCONTROLLER_H
#define TRADEBOTV2_GETDATASCONTROLLER_H
#include <string>
#include <thread>
#include <vector>

struct DepthData;
struct CandlesDataFutures;

struct MarketData {
  std::vector<DepthData> depth_data;
  std::vector<std::vector<CandlesDataFutures>> candles_data_futures;
};

class GetDataController {

private:
  std::vector<std::thread> threads;

public:
  GetDataController();
  ~GetDataController();
  std::vector<MarketData> get_market_data();
};

#endif // TRADEBOTV2_GETDATASCONTROLLER_H
