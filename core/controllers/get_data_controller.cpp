//
// Created by makson on 12/1/26.
//
#include "headers/get_data_controller.h"
#include "../../apis/headers/get_candles_data_futures.h"
#include "../../apis/headers/get_depth_data.h"

GetDataController::GetDataController() = default;
GetDataController::~GetDataController() = default;

std::vector<MarketData> GetDataController::get_market_data() {

  GetCandlesDataFutures candles_data_tf_1("BTC-USD", "4h", 200,
                                          "https://open-api.bingx.com",
                                          "/openApi/cswap/v1/market/klines", 1);
  GetCandlesDataFutures candles_data_tf_2("BTC-USD", "6h", 200,
                                          "https://open-api.bingx.com",
                                          "/openApi/cswap/v1/market/klines", 1);
  GetCandlesDataFutures candles_data_tf_3("BTC-USD", "8h", 200,
                                          "https://open-api.bingx.com",
                                          "/openApi/cswap/v1/market/klines", 1);
  GetCandlesDataFutures candles_data_tf_4("BTC-USD", "12h", 200,
                                          "https://open-api.bingx.com",
                                          "/openApi/cswap/v1/market/klines", 1);

  GetDepthData depth_data("https://open-api.bingx.com",
                          "/openApi/cswap/v1/market/depth", "BTC-USD", 100);
  return {MarketData{
      .depth_data = {depth_data.get_depth_data_response()},
      .candles_data_futures = {candles_data_tf_1.response_get_candles_data(),
                               candles_data_tf_2.response_get_candles_data(),
                               candles_data_tf_3.response_get_candles_data(),
                               candles_data_tf_4.response_get_candles_data()}}};
}
