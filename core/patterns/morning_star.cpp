#include "headers/morning_star.h"
#include <cmath>
#include <cstddef>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

double period_ema(const std::vector<double> &closes, size_t pos,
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

void MorningStarPattern::result(std::vector<MarketData> &data) const {

  const double m = 0.3;

  for (auto &item : data) {
    for (auto &c : item.candle_data) {

      std::vector<double> closes;
      for (auto &candle : c.data) {
        closes.push_back(std::stod(candle.close));
      }

      for (size_t i = 3; i < c.data.size(); ++i) {
        const double first_open = std::stod(c.data[i].open);
        const double first_close = closes[i];

        const double second_open = std::stod(c.data[i - 1].open);
        const double second_close = closes[i - 1];

        const double third_open = std::stod(c.data[i - 2].open);
        const double third_close = closes[i - 2];

        const double first_body = first_open - first_close;
        const bool is_first_bearish = first_close < first_open;

        const double second_body = std::abs(second_close - second_open);
        const bool is_second_small = second_body < m * first_body;
        const bool is_second_low =
            second_open <= first_close || second_close <= first_close;

        const double first_midpoint = (first_open + first_close) / 2.0;
        const bool is_third_bullish =
            third_close > third_open && third_close > first_midpoint;

        const double ema = period_ema(closes, i, 20);
        const bool is_downtrend = first_close < ema;

        if (is_first_bearish && is_second_small && is_second_low &&
            is_third_bullish && is_downtrend) {
          std::time_t t = c.data[i - 2].time / 1000;
          std::cout << "morning_star "
                    << std::put_time(std::gmtime(&t), "%d.%m %H:%M")
                    << " UTC\n";
        }
      }
    }
  }
}
