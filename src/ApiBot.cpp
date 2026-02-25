#include "ApiBot.h"

#include <string>
#include <fstream>

static void formatMessage(std::string &str)
{   
    size_t pos = 0;
    while ((pos = str.find('"', pos)) != std::string::npos)
    {
        str.replace(pos, 1, "\\\"");
        pos += 2;
    }
    pos = 0;
    while ((pos = str.find('\n', pos)) != std::string::npos)
    {
        str.replace(pos, 1, "\\n");
        pos += 2;
    }

}

ApiBot::ApiBot(std::string path_to_file_config)
{
    std::ifstream in;
    in.open(path_to_file_config);
    if(!in.is_open())
    {
        throw std::runtime_error("not exist file" + path_to_file_config);
    }

    std::string line;
    while (std::getline(in, line)) {
        std::string key, val;
        
        size_t idx = line.find('=');
        if (idx == std::string::npos) {
            continue;
        }

        key = line.substr(0, idx);
        val = line.substr(idx + 1);

        if (key == "TOKEN")
        {
            token = val;
        } 
        else if (key == "URL_BODY")
        {
            url_body = val;
        }
    }

    in.close();

    if (token == "") 
    {
        throw std::runtime_error("in config no TOKEN");
    }
    if (url_body == "")
    {
        throw std::runtime_error("in config no URL_BODY");
    }

    curl_global_init(CURL_GLOBAL_DEFAULT);
}

int ApiBot::send_message_to_all_users(std::string message)
{
    formatMessage(message);
    CURL *curl = curl_easy_init();
    CURLcode res = CURLE_FAILED_INIT;
    int http_code = 0;
    if (curl) 
    {
        std::string url = url_body + "/send/text/alluser/";
        std::string jsonData = "{ \"message\" : \"" + message + "\"}";

        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, ("Authorization: bearer " + token).c_str());
        headers = curl_slist_append(headers, "Content-Type: application/json");

        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonData.c_str());
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L); 
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);   

        res = curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }
    
    if (res == CURLE_OK)
    {
        return http_code;
    }

    return -1;
}

int ApiBot::send_message_to_user_by_id(std::string message, std::string id)
{
    formatMessage(message);
    CURL *curl = curl_easy_init();
    CURLcode res = CURLE_FAILED_INIT;
    int http_code = 0;
    if (curl) 
    {
        auto url = url_body + "/send/text/user?id=" + id;
        std::string jsonData = "{ \"message\" : \"" + message + "\"}";

        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, ("Authorization: bearer " + token).c_str());
        headers = curl_slist_append(headers, "Content-Type: application/json");

        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonData.c_str());
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 5L); 
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

        res = curl_easy_perform(curl);
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
    }

    if (res == CURLE_OK)
    {
        return http_code;
    }

    return -1;
}

