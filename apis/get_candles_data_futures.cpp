#include "headers/get_candles_data_futures.h"
#include "../apis/structs/candle_data.h"
#include "cpr/timeout.h"
#include "structs/candles_data_futurs.h"
#include <algorithm>
#include <cpr/cpr.h>
#include <functional>
#include <nlohmann/json.hpp>
#include <stdexcept>
#include <string>
#include <vector>

GetCandlesDataFutures::~GetCandlesDataFutures() = default;

CandleData convert_data(CandlesDataFuturesApiDto &data) {

  auto &[open, close, volume, high, low, time] = data;

  CandleData candle{.open = std::stod(open),
                    .close = std::stod(close),
                    .volume = std::stod(volume),
                    .high = std::stod(high),
                    .low = std::stod(low),
                    .time = time};

  return candle;
}

std::vector<CandleData> GetCandlesDataFutures::response_get_candles_data() {

  std::map<std::string, std::string> params = {
      {"symbol", market},
      {"interval", timeframe},
      {"limit", std::to_string(limit)}};

  cpr::Parameters parameters = cpr::Parameters(params);
  cpr::Response response =
      cpr::Get(cpr::Url{hostname + route}, parameters, cpr::Timeout(10000));

  if (response.error) {
    throw std::runtime_error("Network error" + response.error.message);
  }

  if (response.status_code != 200) {
    throw std::runtime_error("HTTP request failed to get candles: " +
                             std::to_string(response.status_code) +
                             ", response: " + response.text);
  }

  nlohmann::json data = nlohmann::json::parse(response.text).at("data");

  std::vector<CandleData> candles;
  for (const auto &item : data) {
    CandlesDataFuturesApiDto candle;
    item.at("open").get_to(candle.open);
    item.at("close").get_to(candle.close);
    item.at("volume").get_to(candle.volume);
    item.at("low").get_to(candle.low);
    item.at("high").get_to(candle.high);
    item.at("time").get_to(candle.time);
    auto data = convert_data(candle);
    candles.push_back(convert_data(candle));
  };

  std::ranges::sort(candles, std::ranges::greater{}, &CandleData::time);

  return candles;
}
