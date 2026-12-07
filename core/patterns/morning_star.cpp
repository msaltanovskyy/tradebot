#include "headers/morning_star.h"
#include <cmath>
#include <iostream>
#include <string>

void MorningStarPattern::result(std::vector<MarketData> &data) const {

  const double m = 0.3;

  for (auto &item : data) {
    for (auto &c : item.candle_data) {
      for (size_t i = 2; i < c.data.size(); ++i) {
        const auto &first = c.data[i - 2];
        const auto &second = c.data[i - 1];
        const auto &third = c.data[i];

        const double first_open = std::stod(first.open);
        const double first_close = std::stod(first.close);

        const double second_open = std::stod(second.open);
        const double second_close = std::stod(second.close);

        const double third_open = std::stod(third.open);
        const double third_close = std::stod(third.close);

        const bool is_first_bearish = first_close < first_open;
        const double first_body = first_open - first_close;

        const double second_body = std::abs(second_close - second_open);
        const bool is_second_small = second_body < m * first_body;

        const double first_midpoint = (first_open + first_close) / 2.0;
        const bool is_third_bullish =
            (third_close > third_open) && (third_close > first_midpoint);

        const bool is_morning_star =
            is_first_bearish && is_second_small && is_third_bullish;

        if (is_morning_star) {
          std::cout << "Is morning_star";
        }

        std::cout << "not morning_star";
      }
    }
  }
}
