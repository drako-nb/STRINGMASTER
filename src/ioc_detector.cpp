#include <cstddef>
#include <vector>
#include <windows.h>
#include "string_extractor.hpp"
#include <regex>


std::vector<FoundString> ioc_detector(std::vector<FoundString>& ascii_strings,std::vector<FoundString>& utf16_strings){

    std::vector<FoundString> iocs_result;
    std::regex url_regex(R"(https://[^\s"'<>]+\.(com|net|it|eu)(/[^\s"'<>]*)?)");
    std::regex urlnp_regex(R"(http://[^\s"'<>]+\.(com|net|it|eu)(/[^\s"'<>]*)?)");
    
    bool resulturl;
    for (size_t i = 0; i < ascii_strings.size(); i++) {
        resulturl = std::regex_search(ascii_strings[i].value,url_regex);
        if (resulturl) {
            iocs_result.push_back({ascii_strings[i].offset,ascii_strings[i].value,"url"});
        }
    }

    return iocs_result;
}