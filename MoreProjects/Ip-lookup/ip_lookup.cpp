
#include <iostream>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

size_t WriteCallback(void* contents, size_t size,
                     size_t nmemb, void* userp)
{
    size_t totalSize = size * nmemb;

    auto* response = static_cast<std::string*>(userp);
    response->append(static_cast<char*>(contents), totalSize);

    return totalSize;
}

int main()
{
    CURL* curl = curl_easy_init();

    if (!curl)
    {
        std::cerr << "Curl initialization failed\n";
        return 1;
    }

    std::string response;

    curl_easy_setopt(curl, CURLOPT_URL,
                     "http://ip-api.com/json/");

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,
                     WriteCallback);

    curl_easy_setopt(curl, CURLOPT_WRITEDATA,
                     &response);

    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    CURLcode result = curl_easy_perform(curl);

    if (result != CURLE_OK)
    {
        std::cerr << "Network error: "
                  << curl_easy_strerror(result) << '\n';

        curl_easy_cleanup(curl);
        return 1;
    }

    long httpCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE,
                      &httpCode);

    curl_easy_cleanup(curl);

    if (httpCode != 200)
    {
        std::cerr << "HTTP error: " << httpCode << '\n';
        return 1;
    }

    try
    {
        json data = json::parse(response);

        if (data.value("status", "") != "success")
        {
            std::cerr << "IP lookup failed\n";
            return 1;
        }

        std::cout << "IP: " << data.value("query", "") << '\n';
        std::cout << "City: " << data.value("city", "") << '\n';
        std::cout << "Country: " << data.value("country", "") << '\n';

        std::cout << "Latitude: " << data.value("lat", 0.0) << '\n';
        std::cout << "Longitude: " << data.value("lon", 0.0) << '\n';

        std::cout << "Organization: " << data.value("isp", "") << '\n';
        std::cout << "Region: " << data.value("regionName", "") << '\n';
        std::cout << "Timezone: " << data.value("timezone", "") << '\n';
    }
    catch (const std::exception& e)
    {
        std::cerr << "JSON error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
