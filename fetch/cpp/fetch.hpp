#include <fstream>
#include <string_view>
#include <filesystem>
#include <curl/curl.h>
#include <stdio.h>
#ifndef CUTILS_CPP_FETCH__
#define CUTILS_CPP_FETCH__

#define TODO_NAME TODO_NAME
#define CUTILS_CPP_FETCH_RET_ERR(code) return (err = code)
class TODO_NAME
{
    std::filesystem::path (*path_generator)();
    CURL* curl;
    uint32_t flags;

    static void try_delete(const std::filesystem::path& path)
    {
        std::error_code ec;
        std::filesystem::remove(path, ec);
    }

    static std::array<std::string_view, 2> split_protocol_resource(std::string_view uri)
    {
        std::array<std::string_view, 2> svs;
        auto pos = uri.find("://");
        svs[0] = uri.substr(0, pos);
        svs[1] = uri.substr(pos + 3);
        return svs;
    }
    
public:
    CURLcode curl_err = CURLE_OK;
    std::error_code stdcpp_err; // i have no idea how std::error_code works, its here for completeness sake
    int err;

    static inline constexpr uint32_t NO_SECURE = 0x1; 
    static inline constexpr uint32_t DELETE_ON_FAILURE = 0x2; 


    static inline constexpr int FILE_CREATION_ERROR = 1;
    static inline constexpr int CURL_ERROR = 2;
    static inline constexpr int UNKNOWN_PROTOCOL = 3;


    // will throw std::runtime_error if fails to initialize an easy handle
    // NEEDS LIBCURL TO BE INITIALIZED!!!!
    TODO_NAME(uint32_t flags = 0) : 
    path_generator{nullptr},
    flags{flags}
    {
        curl = curl_easy_init();
        if(!curl)
            throw std::runtime_error{"Failed to initialize curl"};
    }

    TODO_NAME& add_flags(uint32_t a_flags)
    {
        flags |= a_flags;
        return *this;
    }

    TODO_NAME& remove_flags(uint32_t r_flags)
    {
        flags &= ~r_flags;
        return *this;
    }

    TODO_NAME& set_flags(uint32_t s_flags)
    {
        flags = s_flags;
        return *this;
    }

    TODO_NAME& set_path_generator(std::filesystem::path (*s_path_generator)())
    {
        path_generator = s_path_generator;
        return *this;
    }

    int fetch_to(std::string_view uri, const std::filesystem::path& to)
    {
        auto [protocol, resource] = split_protocol_resource(uri);

        if(protocol == "file")
        {
            std::filesystem::copy_file(resource, to, std::filesystem::copy_options::overwrite_existing, stdcpp_err);
        }
        else if(protocol == "http" || protocol == "ftp")
        {
            std::string url{uri}; // we need the null termination
            CURLcode cc;

            FILE* file = fopen(to.c_str(), "wb");
            if(!file)
            {
                CUTILS_CPP_FETCH_RET_ERR(FILE_CREATION_ERROR);
            }

            // set url
            cc = curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            if(cc != CURLE_OK) { curl_err = cc; CUTILS_CPP_FETCH_RET_ERR(CURL_ERROR); }

            // output file
            cc = curl_easy_setopt(curl, CURLOPT_WRITEDATA, file);
            if(cc != CURLE_OK) { curl_err = cc; CUTILS_CPP_FETCH_RET_ERR(CURL_ERROR); }

            curl_err = curl_easy_perform(curl);

            fclose(file);

            if(curl_err != CURLE_OK)
            {
                if(flags & DELETE_ON_FAILURE)
                    try_delete(to);
                CUTILS_CPP_FETCH_RET_ERR(CURL_ERROR);
            }

            return 0;
        }
        CUTILS_CPP_FETCH_RET_ERR(UNKNOWN_PROTOCOL);
    }

    // for any protocols other than file needs path_generator to be set
    std::ifstream fetch_and_open(std::string_view uri)
    {
        auto [protocol, resource] = split_protocol_resource(uri);
        if(protocol == "file")
        {
            // why cant construct directly from string_view :sob:
            return std::ifstream{std::string(resource)};
        }
        else if(protocol == "http" || protocol == "ftp")
        {
            auto p = path_generator();
            fetch_to(uri, p);
            return std::ifstream{p};
        }
        err = UNKNOWN_PROTOCOL;
        return std::ifstream{};
    }
    
    ~TODO_NAME()
    {
        if(curl)
            curl_easy_cleanup(curl);
    }
};
#undef CUTILS_CPP_FETCH_RET_ERR
#endif // CUTILS_CPP_FETCH__