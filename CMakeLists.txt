cmake_minimum_required(VERSION 4.4)
project(tradebotV2)

set(CMAKE_CXX_STANDARD 20)

add_subdirectory(lib/cpr)

add_executable(tradebotV2 main.cpp
        api/get_candles_data_futures.cpp
        api/headers/get_candles_data_futures.h
        api/structs/candles_data_futurs.h
        api/get_candles_data_spot.cpp
        api/headers/get_candles_data_spot.h
        api/structs/candles_data_spot.h
        api/get_depth_data.cpp
        api/headers/get_depth_data.h
        api/structs/depth_data.h)

target_link_libraries(tradebotV2 PRIVATE cpr::cpr)