//
// Created by makson on 11/26/26.
//

#ifndef TRADEBOTV2_GET_DEPTH_DATA_H
#define TRADEBOTV2_GET_DEPTH_DATA_H

#include <string>
#include <vector>
#include "../structs/depth_data.h"

class GetDepthData {

private:
    std::string hostname;
    std::string route;
    std::string market;
    int64_t limit;
    int64_t timestamp;
public:
    GetDepthData(std::string hostname,
        std::string route,
        std::string market,
        int64_t limit,
        int64_t timestamp)
    :hostname(std::move(hostname)),
    route(std::move(route)),
    market(std::move(market)),
    limit(limit),
    timestamp(timestamp){}
    ~GetDepthData();

    std::vector<DepthData> get_depth_data_response();

};


#endif //TRADEBOTV2_GET_DEPTH_DATA_H
