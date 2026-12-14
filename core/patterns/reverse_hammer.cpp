#include "./headers/reverse_hammer.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ctime>
#include <iomanip>
#include <iostream>

void ReverseHammer::result(MarketData &data) const {

  for (const auto &c : data.candle_data) {
    for (size_t i = 3; i < c.data.size(); ++i) {
      const double body = std::abs(c.data[i].close - c.data[i].open);
      double lower_shadow =
          std::min(c.data[i].open, c.data[i].close) - c.data[i].low;
      double upper_shadow =
          c.data[i].high - std::max(c.data[i].open, c.data[i].close);
      double total_range = c.data[i].high - c.data[i].low;

      bool is_hammer = (total_range > 0) && (body > 0) &&
                       (upper_shadow >= 0.6 * body) &&
                       (lower_shadow <= 0.1 * total_range);

      if (is_hammer) {
        time_t t = c.data[i].time / 1000;
        std::cout << "reverse_hammer "
                  << std::put_time(std::gmtime(&t), "%d.%m %H:%M") << " UTC, "
                  << "timeframe: " << c.timeframes << "\n";
      }
    }
  }
}
