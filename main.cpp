#include "core/controllers/headers/get_data_controller.h"
#include "core/patterns/headers/core_patterns.h"
#include <iostream>

int main() {

  GetDataController maket_data;

  auto data = maket_data.get_market_data();

  CorePatterns core_patterns;
  core_patterns.executable(data);

  return 0;
}
