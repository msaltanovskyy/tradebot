#include "core/controllers/headers/get_data_controller.h"
#include <iostream>

int main() {

  GetDataController maket_data;
  auto data = maket_data.get_market_data();

  for (const auto &item_market_data : data) {
    for (const auto &item_market : item_market_data.candles_data_futures) {
      for (const auto &candles : item_market) {
        std::cout << candles.open << std::endl;
        std::cout << candles.close << std::endl;
        std::cout << candles.volume << std::endl;
        std::cout << candles.high << std::endl;
        std::cout << candles.low << std::endl;
        std::cout << candles.time << std::endl;
      }
    }
  }

  return 0;
}
