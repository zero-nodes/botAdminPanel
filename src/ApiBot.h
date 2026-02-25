#pragma once

#include <curl/curl.h>
#include <string>


class ApiBot 
{
public:
    ApiBot(std::string path_to_file_config);
    inline ~ApiBot() 
    { 
        curl_global_cleanup();
    }

    int send_message_to_all_users(std::string message);
    int send_message_to_user_by_id(std::string message, std::string id);
private:
    std::string token;
    std::string url_body;
};
