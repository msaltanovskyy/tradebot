//
// Created by makson on 11/26/26.
//

#ifndef TRADEBOTV2_DEPTHDATA_H
#define TRADEBOTV2_DEPTHDATA_H
#include <cstdint>
#include <string>
#include <vector>

struct Depths {
  std::vector<std::string> asks;
  std::vector<std::string> bids;
};

struct DepthData {
  int64_t timestamp;
  std::vector<Depths> data;
};

#endif // TRADEBOTV2_DEPTHDATA_H
