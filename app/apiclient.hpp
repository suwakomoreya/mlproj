#pragma once
#include <string>
struct predictioninput{
    double current_power;
    double previous_hour_power;
    double same_hour_yesterday;
    double rolling_mean_24h;

    int hour;
    int day_of_week;
    int month;
};
struct predictionresult{
    bool success;
    double consumption;
    std::string error;
};
predictionresult getPrediction(const predictioninput& input);
// make json request, send w libcurl and return getprediction();
