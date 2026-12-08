#include <cstddef>
#include <windows.h>
#include "string_extractor.hpp"
#include <regex>


int ioc_detector(std::vector<FoundString>& ascii_strings,std::vector<FoundString>& utf16_strings){

    std::regex url_regex(R"(https://[^\s"'<>]+\.(com|net|it|eu)(/[^\s"'<>]*)?)");
    std::regex urlnp_regex(R"(http://[^\s"'<>]+\.(com|net|it|eu)(/[^\s"'<>]*)?)");
    
    bool resulturl;
    for (size_t i = 0; i < ascii_strings.size(); i++) {
        resulturl = std::regex_search(ascii_strings[i].value,url_regex);

    }

    return 0;
}