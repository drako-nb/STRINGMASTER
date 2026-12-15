#include <cstddef>
#include <string>
#include <vector>
#include <windows.h>
#include "string_extractor.hpp"
#include <regex>


std::vector<FoundString> ioc_detector(std::vector<FoundString>& ascii_strings,std::vector<FoundString>& utf16_strings){

    std::vector<FoundString> iocs_result;
    bool resulturl;
    bool resultipv4;
    bool resultipv6;
    bool resultdomain;
    bool resultwindowspath;
    bool resultlinuxpath;
    //regex
    std::regex url_regex(R"(https?://[^\s"'<>]+\.[a-zA-Z]{2,}(/[^\s"'<>]*)?)");
    std::regex ipv4_regex(R"(\b(?:(?:25[0-5]|2[0-4]\d|1\d\d|[1-9]?\d)\.){3}(?:25[0-5]|2[0-4]\d|1\d\d|[1-9]?\d)\b)");
    std::regex ipv6_regex(R"(\b(?:[0-9A-Fa-f]{1,4}:){7}[0-9A-Fa-f]{1,4}\b|\b(?:[0-9A-Fa-f]{1,4}:){1,7}:(?![0-9A-Fa-f:]))");
    std::regex domain_regex(R"(([a-zA-Z0-9-]+\.)+[a-zA-Z]{2,}(/[^\s"'<>]*)?)");
    std::regex linuxpath_regex(R"((?:/[^/\s"'<>]+)+/?)");
    std::regex windowspath_regex(R"([a-zA-Z]:\\(?:[^\\/\s"'<>]+\\)*[^\\/\s"'<>]*)");



    //ascii
    for (size_t i = 0; i < ascii_strings.size(); i++) {

        std::string asv = ascii_strings[i].value;
        size_t aso = ascii_strings[i].offset;

        resulturl = std::regex_search(asv,url_regex);
        resultipv4 = std::regex_search(asv,ipv4_regex);
        resultipv6 = std::regex_search(asv,ipv6_regex);
        resultdomain = std::regex_search(asv,domain_regex);
        resultlinuxpath = std::regex_search(asv,linuxpath_regex);
        resultwindowspath = std::regex_search(asv,windowspath_regex);


        if (resulturl) {
            iocs_result.push_back({aso,asv,"url"});
        }
        else if (resultdomain) {
            iocs_result.push_back({aso,asv,"domain"});
        }    
        if (resultipv4) {
            iocs_result.push_back({aso,asv,"ip"});
        }
        if (resultipv6) {
            iocs_result.push_back({aso,asv,"ip"});
        }

        if (resultlinuxpath) {
            iocs_result.push_back({aso,asv,"path"});
        }   
        if (resultwindowspath) {
            iocs_result.push_back({aso,asv,"path"});
        }   
        //registy key
        if (starts_with(asv, "HKEY_LOCAL_MACHINE") || starts_with(asv, "HKEY_CURRENT_USER") ||
            starts_with(asv, "HKEY_CLASSES_ROOT")  || starts_with(asv, "HKEY_USERS") ||
            starts_with(asv, "HKEY_CURRENT_CONFIG") || starts_with(asv, "HKLM")) {
            iocs_result.push_back({aso, asv, "regkey"});}
    }



    //UTF16
    for (size_t i = 0; i < utf16_strings.size(); i++) {

        std::string usv = utf16_strings[i].value;
        size_t uso = utf16_strings[i].offset;

        resulturl = std::regex_search(usv,url_regex);
        resultipv4 = std::regex_search(usv,ipv4_regex);
        resultipv6 = std::regex_search(usv,ipv6_regex);
        resultdomain = std::regex_search(usv,domain_regex);
        resultlinuxpath = std::regex_search(usv,linuxpath_regex);
        resultwindowspath = std::regex_search(usv,windowspath_regex);


        if (resulturl) {
            iocs_result.push_back({uso,usv,"url"});
        }
        else if (resultdomain) {
            iocs_result.push_back({uso,usv,"domain"});
        }    
        if (resultipv4) {
            iocs_result.push_back({uso,usv,"ip"});
        }
        if (resultipv6) {
            iocs_result.push_back({uso,usv,"ip"});
        }

        if (resultlinuxpath) {
            iocs_result.push_back({uso,usv,"path"});
        }   
        if (resultwindowspath) {
            iocs_result.push_back({uso,usv,"path"});
        }   
        //registy key
        if (starts_with(usv, "HKEY_LOCAL_MACHINE") || starts_with(usv, "HKEY_CURRENT_USER") ||
            starts_with(usv, "HKEY_CLASSES_ROOT")  || starts_with(usv, "HKEY_USERS") ||
            starts_with(usv, "HKEY_CURRENT_CONFIG") || starts_with(usv, "HKLM")) {
                iocs_result.push_back({uso, usv, "regkey"});}
    }


    return iocs_result;
}