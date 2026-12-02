//
// Created by makson on 11/26/26.
//

#ifndef TRADEBOTV2_DEPTHDATA_H
#define TRADEBOTV2_DEPTHDATA_H
#include <cstdint>
#include <string>
#include <vector>

struct DepthData {
  std::uint64_t timestamp;
  std::vector<std::vector<std::string>> asks;
  std::vector<std::vector<std::string>> bids;
};

#endif // TRADEBOTV2_DEPTHDATA_H
