//
// Created by makson on 11/26/26.
//

#include "headers/get_depth_data.h"
#include <map>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>


std::vector<DepthData> GetDepthData::get_depth_data_response() {

    std::map<std::string, std::string> params{
        {"market", market},
        {"interval", std::to_string(limit)}
    };

    cpr::Parameters parameters = cpr::Parameters(params);
    cpr::Response response = cpr::Get(cpr::Url(hostname + route), parameters);

    if (response.status_code != 200) {
        throw std::runtime_error(
    "HTTP request failed: " + std::to_string(response.status_code) +
    ", response: " + response.text);
    }

    nlohmann::json data = nlohmann::json::parse(response.text).at("data");

    std::vector<DepthData> depth;
    for (const auto& item : data) {
        DepthData depth_data;
        item.at("asks").get_to(depth_data.asks);
        item.at("bids").get_to(depth_data.bids);
        depth.push_back(std::move(depth_data));
    }

    return depth;


}
