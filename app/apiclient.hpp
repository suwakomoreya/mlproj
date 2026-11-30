#pragma once
#include <string>
struct predictionresult{
    bool success;
    double consumption;
    std::string error;
};
predictionresult getPrediction();
// make json request, send w libcurl and return getprediction();
