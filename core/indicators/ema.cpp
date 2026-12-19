#include "./headers/ema.h"
#include "../models/market_data.h"
#include <cstddef>
#include <vector>

double EmaIndicator::result(size_t period, MarketData &data) {
  if (period == 0 || data.candle_data.empty()) {
    return 0.0;
  }

  const auto &candles = data.candle_data.begin();

  if (candles->data.size() < period) {
    return 0.0;
  }
  // smoothing factor
  const double k = 2.0 / (period + 1);
  double sum = 0.0;
  size_t n = candles->data.size();
  for (size_t i = n - period; i < n; ++i) {
    sum += candles->data.data()[i].close;
  }
  double ema = sum / period;
  for (size_t i = n - period; i > 0; --i) {
    ema = (candles->data.data()[i - 1].close * k) + (ema * (1.0 - k));
  }
  return ema;
}
