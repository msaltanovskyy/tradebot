#ifndef TRADEBOTV2_CANDLESDATA_H
#define TRADEBOTV2_CANDLESDATA_H
#include <string>

struct CandlesDataFuturesApiDto {
  std::string open;
  std::string close;
  std::string high;
  std::string low;
  std::string volume;
  int64_t time;
};

#endif // TRADEBOTV2_CANDLESDATA_H
