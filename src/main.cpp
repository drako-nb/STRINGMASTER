#include "file_reader.hpp"
#include "validator.hpp"
#include <stdio.h>

int main(int argc, const char* argv[]) { 
    HANDLE hFile = file_reader(argc, argv);
    if (hFile == INVALID_HANDLE_VALUE) {
        return 1;
    }

    int architecture = 0;
    int result = validator(hFile, &architecture);

    if (result == 0) {
        printf("Architecture: %d bit\n", architecture);
    } else {
        printf("(not valid file...  %d)\n", result);
    }

    CloseHandle(hFile);
    return 0;
}