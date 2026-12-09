//
// Created by makson on 11/26/26.
//

#include "headers/get_depth_data.h"
#include "cpr/timeout.h"
#include "structs/depth_data.h"
#include <cpr/cpr.h>
#include <map>
#include <nlohmann/json.hpp>
#include <string>

GetDepthData::~GetDepthData() = default;

DepthData GetDepthData::get_depth_data_response() {

  std::map<std::string, std::string> params{{"symbol", market},
                                            {"limit", std::to_string(limit)}};

  cpr::Parameters parameters = cpr::Parameters(params);
  cpr::Response response =
      cpr::Get(cpr::Url(hostname + route), parameters, cpr::Timeout(10000));

  if (response.error) {
    cpr::Timeout(10000);
    throw std::runtime_error("Network error" + response.error.message);
  }
  if (response.status_code != 200) {
    throw std::runtime_error(
        "HTTP request failed: " + std::to_string(response.status_code) +
        ", response: " + response.text);
  }

  nlohmann::json json = nlohmann::json::parse(response.text);
  const auto &response_data = json.at("data");

  DepthData result;
  response_data.at("T").get_to(result.timestamp);

  Depths depths;
  response_data.at("asks").get_to(depths.asks);
  response_data.at("bids").get_to(depths.bids);

  result.data.push_back(std::move(depths));

  return result;
}
