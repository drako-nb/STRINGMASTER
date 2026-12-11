#pragma once
#include <vector>
#include <windows.h>
#include "string_extractor.hpp"



std::vector<FoundString> ioc_detector(std::vector<FoundString>& ascii_strings,std::vector<FoundString>& utf16_strings);