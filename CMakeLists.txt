cmake_minimum_required(VERSION 4.2.3)
project(tradebotV2)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(lib/cpr)

add_executable(tradebotV2 main.cpp
        apis/get_candles_data_futures.cpp
        apis/headers/get_candles_data_futures.h
        apis/structs/candles_data_futurs.h
        apis/get_depth_data.cpp
        apis/headers/get_depth_data.h
        apis/structs/depth_data.h
        core/patterns/morning_star.cpp
        core/patterns/headers/morning_star.h
        core/patterns/headers/hammer.h
        core/patterns/hammer.cpp
        core/controllers/get_data_controller.cpp
        core/controllers/headers/get_data_controller.h
        core/patterns/headers/core_patterns.h
        core/patterns/core_patterns.cpp
        core/models/market_data.h
        core/patterns/headers/reverse_hammer.h
        core/patterns/reverse_hammer.cpp
        core/indicators/headers/core_indicators.h
        core/indicators/headers/ema.h
        core/indicators/core_indicators.cpp
        core/indicators/ema.cpp)

target_link_libraries(tradebotV2 PRIVATE cpr::cpr)
