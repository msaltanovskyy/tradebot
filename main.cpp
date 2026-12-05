

#include "core/controllers/headers/get_data_controller.h"
#include <iostream>

int main() {

  GetDataController maket_data;

  auto data = maket_data.get_market_data();

  for (const auto &item : data) {
    for (const auto &candles : item.candle_data) {
      std::cout << candles.timeframes << std::endl;
      for (const auto &candel : candles.data) {
        std::cout << candel.open << std::endl;
      }
    }
  }

  return 0;
}
