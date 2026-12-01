//
// Created by makson on 11/26/26.
//

#include "headers/get_depth_data.h"
#include <map>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

GetDepthData::~GetDepthData() = default;

std::vector<DepthData> GetDepthData::get_depth_data_response() {

    std::map<std::string, std::string> params{
        {"symbol", market},
        {"limit", std::to_string(limit)}
    };

    cpr::Parameters parameters = cpr::Parameters(params);
    cpr::Response response = cpr::Get(cpr::Url(hostname + route), parameters);

    if (response.status_code != 200) {
        throw std::runtime_error(
    "HTTP request failed: " + std::to_string(response.status_code) +
    ", response: " + response.text);
    }

    nlohmann::json json = nlohmann::json::parse(response.text);
    const auto& data = json.at("data");

    DepthData depth_data;
    data.at("T").get_to(depth_data.timestamp);
    data.at("asks").get_to(depth_data.asks);
    data.at("bids").get_to(depth_data.bids);

    return {std::move(depth_data)};

}
