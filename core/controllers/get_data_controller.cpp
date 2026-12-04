#include "headers/get_data_controller.h"
#include "../../apis/headers/get_candles_data_futures.h"
#include "../../apis/headers/get_depth_data.h"
#include <future>
#include <string>
#include <vector>

GetDataController::GetDataController() = default;
GetDataController::~GetDataController() = default;

std::vector<MarketData> GetDataController::get_market_data() {
  auto fetch_candles = [](const std::string &tf) {
    GetCandlesDataFutures req("BTC-USDT", tf, 200, "https://open-api.bingx.com",
                              "/openApi/swap/v3/quote/klines", 1);
    return req.response_get_candles_data();
  };

  auto tf_1 = std::async(std::launch::async, fetch_candles, "4h");
  auto tf_2 = std::async(std::launch::async, fetch_candles, "6h");
  auto tf_3 = std::async(std::launch::async, fetch_candles, "8h");
  auto tf_4 = std::async(std::launch::async, fetch_candles, "12h");

  auto depth = std::async(std::launch::async, []() {
    GetDepthData req("https://open-api.bingx.com",
                     "/openApi/swap/v2/quote/depth", "BTC-USDT", 100);
    return req.get_depth_data_response();
  });

  MarketData market_data;
  market_data.depth_data = depth.get();

  market_data.candle_data.push_back({"6h", tf_1.get()});
  market_data.candle_data.push_back({"8h", tf_2.get()});
  market_data.candle_data.push_back({"4h", tf_3.get()});
  market_data.candle_data.push_back({"12h", tf_4.get()});

  std::vector<MarketData> data;
  data.push_back(std::move(market_data));
  return data;
}
