#ifndef TRADEBOTV2_CANDLESDATA
#define TRADEBOTV2_CANDLESDATA

#include <cstdint>
struct CandleData {

  double open;
  double close;
  double volume;
  double high;
  double low;
  int64_t time;
};

#endif /* ifdef TRADEBOTV2_CANDLESDATA */
