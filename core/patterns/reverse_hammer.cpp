#include "./headers/reverse_hammer.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <unistd.h>
#include <vector>

double period_ema1(const std::vector<double> &closes, size_t pos,
                   size_t period) {

  if (closes.size() < pos + period) {
    return 0.0;
  }

  const double k = 2.0 / (period + 1);
  size_t start_idx = closes.size() - period;
  double sum = 0.0;

  for (size_t i = start_idx; i < closes.size(); ++i) {
    sum += closes[i];
  }

  double ema = sum / period;

  for (size_t i = start_idx; i > pos; --i) {
    ema = (closes[i - 1] * k) + (ema * (1.0 - k));
  }

  return ema;
}

void ReverseHammer::result(MarketData &data) const {

  for (const auto &c : data.candle_data) {

    std::vector<double> closes = {};
    for (auto &candle : c.data) {
      closes.push_back((candle.close));
    }

    for (size_t i = 1; i < c.data.size(); ++i) {
      const double body = std::abs(c.data[i].close - c.data[i].open);
      double lower_shadow =
          std::min(c.data[i].open, c.data[i].close) - c.data[i].low;
      double upper_shadow =
          c.data[i].high - std::max(c.data[i].open, c.data[i].close);
      double total_range = c.data[i].high - c.data[i].low;

      bool is_reverse_hammer = (total_range > 0) && (body > 0) &&
                               (upper_shadow >= 2 * body) &&
                               (upper_shadow >= 0.6 * total_range) &&
                               (lower_shadow <= 0.1 * total_range) &&
                               (c.data[i].close < period_ema1(closes, i, 20));

      if (is_reverse_hammer) {
        time_t t = c.data[i].time / 1000;
        std::cout << "reverse_hammer "
                  << std::put_time(std::gmtime(&t), "%d.%m %H:%M") << " UTC, "
                  << "timeframe: " << c.timeframes << "\n";
      }
    }
  }
}
