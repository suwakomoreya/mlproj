#include <curl/curl.h>
#include <bits/stdc++.h>
#include <nlohmann/json.hpp>

#include "apiclient.hpp"

using json = nlohmann::json;

size_t Writecallback(void* contents,size_t size, size_t nmemb, std::string* output){
    size_t totalSize = size *nmemb;
    output->append(static_cast<char*>(contents),totalSize);
    return totalSize;
}

predictionresult getPrediction(const predictioninput&input){
    predictionresult result{};
    
    CURL* curl = curl_easy_init();
    if(curl == nullptr){
        result.success = false;
        result.error = "curl failed to init";
        return result;
    }

    json request = {
        {"current_power", input.current_power},
        {"previous_hour_power", input.previous_hour_power},
        {"same_hour_yesterday", input.same_hour_yesterday},
        {"rolling_mean_24h", input.rolling_mean_24h},
        {"hour", input.hour},
        {"day_of_week", input.day_of_week},
        {"month",input.month}
    };
    request["hourly_readings"]={
        0.45, 0.42, 0.39, 0.41, 0.43, 0.50,
        0.62, 0.75, 0.81, 0.78, 0.72, 0.69,
        0.71, 0.73, 0.76, 0.82, 0.91, 1.05,
        1.12, 1.08, 0.95, 0.83, 0.70, 0.58
    };/*
    request["same_hour_yesterday"] = 0.65;
    request["hour"] =0;
    request["day_of_week"] =1;
    request["month"] =11;
    */
    std::string requestBody = request.dump();
    std::string responseBody;

    curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, "http://127.0.0.1:8000/predict");
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, requestBody.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Writecallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseBody);

    CURLcode curlresult = curl_easy_perform(curl);
    long statusCode =0;
    curl_easy_getinfo(curl,CURLINFO_RESPONSE_CODE, &statusCode);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if(curlresult != CURLE_OK){
        result.success = false;
        result.error = curl_easy_strerror(curlresult);
        return result;
    }
    if(statusCode != 200){
        result.success = false;
        result.error = "API returned HTTP " + std::to_string(statusCode) + ": " + responseBody;
        return result;
    }
    try{
        // std::cout << "api response: "<< responseBody << '\n';
        json response = json::parse(responseBody);
        
        result.consumption = response.at("predicted_consumption").get<double>();
        result.success = true;
    }
    catch(const json::exception& e){
        result.success = false;
        result.error = e.what();
    }

    return result;
}