#include <bits/stdc++.h>
#include <nlohmann/json.hpp>
#include <curl/curl.h>
using json = nlohmann::json;
size_t WriteCallback(
    void* contents,
    size_t size,
    size_t nmemb,
    std::string* output

){
    size_t totalSize = size * nmemb;
    output->append(static_cast<char*>(contents),totalSize);
    return totalSize;
}

int main(){
    curl_global_init(CURL_GLOBAL_DEFAULT);
    CURL* curl = curl_easy_init();
    if(!curl){
        std::cerr << "failed to init curl\n";
        curl_global_cleanup();
        return 1;
    }
    json request;

    request["hourly_readings"] = {
        1.8, 2.1, 2.3, 2.0, 1.9, 2.4,
        2.2, 2.5, 2.7, 2.1, 1.9, 2.0,
        2.3, 2.4, 2.2, 2.6, 2.8, 2.5,
        2.1, 2.0, 1.8, 2.2, 2.4, 2.3
    };
    request["same_hour_yesterday"] = 2.1;
    request["hour"] = 18;
    request["day_of_week"]=2;
    request["month"] = 11;
    
    std::string requestBody = request.dump();
    std::string response;

    //configure http request
    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers,"Content-Type: application/json");
    headers = curl_slist_append(headers, "Expect,");

    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, requestBody.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, static_cast<long>(requestBody.size()));

    curl_easy_setopt(curl, CURLOPT_URL, "http://127.0.0.1:8000/predict");

    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    


    // sending a reques
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

    std::cout << "sending requueest \n" << std::flush;

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_HTTP_VERSION, CURL_HTTP_VERSION_1_1);
    curl_easy_setopt(curl, CURLOPT_EXPECT_100_TIMEOUT_MS,0L);

    CURLcode result = curl_easy_perform(curl);
    
    std::cout << "request finish \n" << std::flush;

    if(result!= CURLE_OK)
        std::cerr << "request failed" << curl_easy_strerror(result) << "\n";
    
    else{
        long statusCode=0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE,&statusCode);
        std::cout << "HTTP status: " << statusCode << "\n";
        std::cout << "esponse: " << response << '\n';
        
        if(statusCode==0){
            json resultJson = json::parse(response);
            
            double prediction = resultJson["predicted_consumption"];
            
            std::cout << "predicted consumption" << prediction << " kw\n";
        }
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 0;
}
// 1h 52 min, 2:11pm