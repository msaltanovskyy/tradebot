//
// Created by makson on 11/21/26.
//

#ifndef TRADEBOTV2_CONNECTION_H
#define TRADEBOTV2_CONNECTION_H

#include "../structs/candles_data_futurs.h"
#include <string>
#include <vector>

class GetCandlesDataFutures {

private:
  std::string market;
  std::string timeframe;
  int64_t limit;
  std::string hostname;
  std::string route;

public:
  GetCandlesDataFutures(std::string market, std::string timeframe,
                        int64_t limit, std::string hostname, std::string route)
      : market(std::move(market)), timeframe(std::move(timeframe)),
        limit(limit), hostname(std::move(hostname)), route(std::move(route)) {}

  ~GetCandlesDataFutures();

  std::vector<CandlesDataFutures> response_get_candles_data();
};

#endif // TRADEBOTV2_CONNECTION_H
