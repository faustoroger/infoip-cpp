#include "external_ip.h"

#include <cstddef>
#include <curl/curl.h>
#include <curl/easy.h>
#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
#include <string>

using nlohmann::json;

namespace ExternalIP {

namespace {
size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userData) {
    const size_t totalSize = size * nmemb;

    auto* response = static_cast<std::string*>(userData);

    response->append(static_cast<char*>(contents), totalSize);

    return totalSize;
}

bool request(const std::string& url, json& result) {

    CURL* curl = curl_easy_init();

    if (!curl) {
        return false;
    }

    std::string response;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    // CONNECTTIMEOUT controls the connection establishment time.
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);

    // TIMEOUT controls the total time of the connection operation.
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);

    const CURLcode status = curl_easy_perform(curl);

    long httpCode = 0;

    if (status == CURLE_OK) {
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
    }

    curl_easy_cleanup(curl);

    if (status != CURLE_OK) {
        return false;
    }

    if (httpCode != 200) {
        return false;
    }

    try {
        result = json::parse(response);
    } catch (const json::exception&) {
        return false;
    }

    return true;
}

bool getFromIPWhois(IPInfo& info) {
    json data;

    if (!request("https://ipwho.is/", data)) {
        return false;
    }

    if (!data.value("success", false)) {
        return false;
    }

    info.ip = data.value("ip", "");
    info.country = data.value("country", "");
    info.region = data.value("region", "");
    info.city = data.value("city", "");
    info.isp = data["connection"].value("isp", "");

    return !info.ip.empty();
}

bool getFromIPInfo(IPInfo& info) {
    json data;

    if (!request("https://ipinfo.io/json", data)) {
        return false;
    }

    info.ip = data.value("ip", "");
    info.country = data.value("country", "");
    info.region = data.value("region", "");
    info.city = data.value("city", "");
    info.isp = data.value("org", "");

    return !info.ip.empty();
}

} // namespace

bool getPublicIP(IPInfo& info, std::string& error) {

    // Inicialização da biblioteca
    static const CURLcode curlInit = curl_global_init(CURL_GLOBAL_DEFAULT);

    if (curlInit != CURLE_OK) {
        error = "Failed to initialize libcurl.";
        return false;
    }

    if (getFromIPWhois(info)) {
        return true;
    }

    if (getFromIPInfo(info)) {
        return true;
    }

    error = "Unable to query public IP.";

    return false;
}

} // namespace ExternalIP
