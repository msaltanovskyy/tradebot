//
// Created by makson on 11/26/26.
//

#ifndef TRADEBOTV2_DEPTHDATA_H
#define TRADEBOTV2_DEPTHDATA_H
#include <array>
#include <cstdint>
#include <string>
#include <vector>

using DepthLevel = std::array<std::string, 2>;

struct Depths {
  std::vector<DepthLevel> asks;
  std::vector<DepthLevel> bids;
};

struct DepthData {
  int64_t timestamp;
  std::vector<Depths> data;
};

#endif // TRADEBOTV2_DEPTHDATA_H
