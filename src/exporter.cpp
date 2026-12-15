#include <cstddef>
#include <iostream>
#include <windows.h>
#include "string_extractor.hpp"
#include <fstream>
#include <vector>


std::ostream& operator<<(std::ostream& os, const FoundString& fs) {
    os <<"offset: "<<fs.offset << ", value: " << fs.value << ", category: " << fs.category;
    return os;
}

int exporter(const std::vector<FoundString> iocs_result){


    std::ofstream outtxt("data.txt");
    if (!outtxt) return 1;
    for (const auto& x : iocs_result)
        outtxt << x << '\n';

    std::ofstream outjson("data.json");
    if (!outjson) return 1;

    outjson << "[\n";
    for (size_t i = 0; i < iocs_result.size(); i++) {
        const auto& fs = iocs_result[i];
         outjson << "  {\n"
            << "    \"offset\": " << fs.offset << ",\n"
            << "    \"category\": \"" << fs.category << "\",\n"
            << "    \"value\": \"" << fs.value << "\"\n"
            << "  }";
        if (i + 1 < iocs_result.size()) outjson << ",";
        outjson << "\n";
}
    outjson << "]\n";
    
    return 0;
}