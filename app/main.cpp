#include <iostream>
#include "apiclient.hpp"
int main(){
    predictionresult result = getPrediction();
    if(result.success) {
        std::cout << "predicted consumption: " << result.consumption << "kw\n";

    }
    else{
        std::cout << "error: " << result.error << "\n";
    }
    return 0;
}