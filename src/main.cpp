#include "file_reader.hpp"
#include "validator.hpp"
#include "pe_parser.hpp"
#include "string_extractor.hpp"
#include "exporter.hpp"

int main(int argc, const char* argv[]) { 
    
    HANDLE hFile = file_reader(argc, argv);
    if (hFile == INVALID_HANDLE_VALUE) {
        return 1;
    }

    int architecture = 0;
    char* pBase = nullptr;
    HANDLE hMapping = nullptr;
    DWORD peOffset = 0;
    PIMAGE_OPTIONAL_HEADER32 opt32 = nullptr;
    PIMAGE_OPTIONAL_HEADER64 opt64 = nullptr;
    LARGE_INTEGER size;
    int min_len = 4;
    std::vector<FoundString> ascii_result;
    std::vector<FoundString> utf16_result;
    std::vector<FoundString> iocs_result;

    int result = validator(hFile, &architecture, &pBase, &hMapping, &peOffset, &opt32, &opt64,&size);

    if (result != 0) {
        return 1;
    }

    pe_parser(pBase, peOffset, architecture, opt32, opt64);
    string_extractor(pBase,size,ascii_result,utf16_result,min_len);
    exporter(iocs_result);


    UnmapViewOfFile(pBase);
    CloseHandle(hMapping);
    CloseHandle(hFile);
    return 0;
}