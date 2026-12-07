#include "headers/get_data_controller.h"
#include "../../apis/headers/get_candles_data_futures.h"
#include "../../apis/headers/get_depth_data.h"
#include <fstream>
#include <future>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using json = nlohmann::json;

GetDataController::GetDataController() = default;
GetDataController::~GetDataController() = default;

/*
 *TODO: add cash for config
 *{check_is_changed}
 **/

Config GetDataController::get_config() {

  std::ifstream file("./../../apis/config.json");

  if (!file.is_open()) {
    throw std::runtime_error("Failed to open config.json");
  }

  try {

    json parsed_config = json::parse(file);
    file.close();

    Config config;
    parsed_config.at("market").get_to(config.market);
    parsed_config.at("timeframes").get_to(config.timeframes);
    parsed_config.at("limit_candles").get_to(config.limit_candles);
    parsed_config.at("limit_depth").get_to(config.limit_depth);
    parsed_config.at("hostname").get_to(config.hostname);
    parsed_config.at("route_candle").get_to(config.route_candle);
    parsed_config.at("route_depth").get_to(config.route_depth);

    return config;

  } catch (const json::parse_error &e) {
    std::cout << "Parsing error: " << e.what() << " byte: " << e.byte
              << std::endl;
    throw;
  }
}

std::vector<MarketData> GetDataController::get_market_data() {

  const auto config = get_config();

  auto fetch_candles = [&config](const std::string &tf) {
    GetCandlesDataFutures req(config.market, tf, config.limit_candles,
                              config.hostname, config.route_candle);
    return req.response_get_candles_data();
  };

  auto tf_1 =
      std::async(std::launch::async, fetch_candles, config.timeframes.at(0));
  auto tf_2 =
      std::async(std::launch::async, fetch_candles, config.timeframes.at(1));
  auto tf_3 =
      std::async(std::launch::async, fetch_candles, config.timeframes.at(2));
  auto tf_4 =
      std::async(std::launch::async, fetch_candles, config.timeframes.at(3));

  auto depth = std::async(std::launch::async, [&config]() {
    GetDepthData req(config.hostname, config.route_depth, config.market,
                     config.limit_depth);
    return req.get_depth_data_response();
  });

  MarketData market_data;
  market_data.depth_data = depth.get();

  market_data.candle_data.push_back({config.timeframes.at(0), tf_1.get()});
  market_data.candle_data.push_back({config.timeframes.at(1), tf_2.get()});
  market_data.candle_data.push_back({config.timeframes.at(2), tf_3.get()});
  market_data.candle_data.push_back({config.timeframes.at(3), tf_4.get()});

  std::vector<MarketData> data;
  data.push_back(std::move(market_data));
  return data;
}
