#include <thread>
#include "apis/headers/get_candles_data_futures.h"
#include "apis/headers/get_depth_data.h"

int main() {

    GetCandlesDataFutures candles_data_tf_1("BTC-USD","4h",200,"https://open-api.bingx.com",
"/openApi/cswap/v1/market/klines", 1);
    GetCandlesDataFutures candles_data_tf_2("BTC-USD","6h",200,"https://open-api.bingx.com",
        "/openApi/cswap/v1/market/klines", 1);
    GetCandlesDataFutures candles_data_tf_3("BTC-USD","8h",200,"https://open-api.bingx.com",
    "/openApi/cswap/v1/market/klines", 1);
    GetCandlesDataFutures candles_data_tf_4("BTC-USD","12h",200,"https://open-api.bingx.com",
    "/openApi/cswap/v1/market/klines", 1);

    GetDepthData depth_data("https://open-api.bingx.com", "/openApi/cswap/v1/market/depth","BTC-USD",100);


    std::thread t1(&GetCandlesDataFutures::response_get_candles_data, &candles_data_tf_1);
    std::thread t2(&GetCandlesDataFutures::response_get_candles_data, &candles_data_tf_2);
    std::thread t3(&GetCandlesDataFutures::response_get_candles_data, &candles_data_tf_3);
    std::thread t4(&GetCandlesDataFutures::response_get_candles_data, &candles_data_tf_4);
    std::thread t5(&GetDepthData::get_depth_data_response, &depth_data);

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();

}
