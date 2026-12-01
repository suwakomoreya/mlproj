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

    CURLcode globalResult = curl_global_init(CURL_GLOBAL_DEFAULT);
    if (globalResult != CURLE_OK) {
        result.success = false;
        result.error = "curl failed to initialize";
        return result;
    }
    
    CURL* curl = curl_easy_init();
    if(curl == nullptr){
        result.success = false;
        result.error = "curl failed to init";
        curl_global_cleanup();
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
    std::string requestBody = request.dump();
    std::string responseBody;

    curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, "http://127.0.0.1:8000/predict");
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, requestBody.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, Writecallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &responseBody);

    CURLcode curlresult = curl_easy_perform(curl);
    long statusCode =0;
    curl_easy_getinfo(curl,CURLINFO_RESPONSE_CODE, &statusCode);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    curl_global_cleanup();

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
