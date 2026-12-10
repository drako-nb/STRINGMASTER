#pragma once
#include <Windows.h>
#include <string>
#include <vector>
struct FoundString {
    size_t offset;
    std::string value;
    std::string category;
};

int string_extractor(char* pBase, LARGE_INTEGER size,std::vector<FoundString>& ascii_strings,std::vector<FoundString>& utf16_strings, int min_len = 4);