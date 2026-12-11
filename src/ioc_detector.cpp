#include <cstddef>
#include <vector>
#include <windows.h>
#include "string_extractor.hpp"
#include <regex>


std::vector<FoundString> ioc_detector(std::vector<FoundString>& ascii_strings,std::vector<FoundString>& utf16_strings){

    std::vector<FoundString> iocs_result;
    bool resulturl;
    bool resulurlnp;
    bool resultipv4;
    bool resultipv6;

    std::regex url_regex(R"(https://[^\s"'<>]+\.(com|net|it|eu)(/[^\s"'<>]*)?)");
    std::regex urlnp_regex(R"(http://[^\s"'<>]+\.(com|net|it|eu)(/[^\s"'<>]*)?)");
    std::regex ipv4(R"(\b(?:(?:25[0-5]|2[0-4]\d|1\d\d|[1-9]?\d)\.){3}(?:25[0-5]|2[0-4]\d|1\d\d|[1-9]?\d)\b)");
    std::regex ipv6(R"((?<![0-9A-Fa-f:.])(?:[0-9A-Fa-f]{1,4}:){7}[0-9A-Fa-f]{1,4}(?![0-9A-Fa-f:.])|(?<![0-9A-Fa-f:.])(?:[0-9A-Fa-f]{1,4}:){1,7}: (?![0-9A-Fa-f:.]))");


    for (size_t i = 0; i < ascii_strings.size(); i++) {
        resulturl = std::regex_search(ascii_strings[i].value,url_regex);
        resulurlnp = std::regex_search(ascii_strings[i].value,urlnp_regex);
        resultipv4 = std::regex_search(ascii_strings[i].value,ipv4);
        resultipv6 = std::regex_search(ascii_strings[i].value,ipv6);

        if (resulturl) {
            iocs_result.push_back({ascii_strings[i].offset,ascii_strings[i].value,"url"});
        }
        if (resulurlnp) {
            iocs_result.push_back({ascii_strings[i].offset,ascii_strings[i].value,"url"});
        }
        if (resultipv4) {
            iocs_result.push_back({ascii_strings[i].offset,ascii_strings[i].value,"ip"});
        }
        if (resultipv6) {
            iocs_result.push_back({ascii_strings[i].offset,ascii_strings[i].value,"ip"});
        }
    }

    return iocs_result;
}