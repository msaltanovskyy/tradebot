//
// Created by makson on 11/26/26.
//

#ifndef TRADEBOTV2_CANDLESDATASPOT_H
#define TRADEBOTV2_CANDLESDATASPOT_H
#include <string>

struct candles_data_spot {
    std::string openTime;
    std::string open;
    std::string high;
    std::string low;
    std::string close;
    std::string volume;
    std::string closeTime;
    std::string quoteVolume;
};


#endif //TRADEBOTV2_CANDLESDATASPOT_H
