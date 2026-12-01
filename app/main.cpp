#include <iostream>
#include "apiclient.hpp"
int main(){
    predictioninput input{};
    input.current_power = 0.65;
    input.previous_hour_power = 0.62;
    input.same_hour_yesterday = 0.65;
    input.rolling_mean_24h = 0.70;
    input.hour = 1;
    input.day_of_week = 1;
    input.month = 11;
    predictionresult result = getPrediction(input);
    if(result.success) {
        std::cout << "predicted consumption: " << result.consumption << "kw\n";

    }
    else{
        std::cout << "error: " << result.error << "\n";
    }
    return 0;
}
