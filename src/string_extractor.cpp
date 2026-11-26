#include <stdio.h>
#include <windows.h>
#include <cctype>

bool isprintable(unsigned char byte) {
    return std::isprint(byte) != 0;
}

int string_extractor(char* pBase,LARGE_INTEGER size){

for (size_t i = 0; i < size.QuadPart; i++) {
    if (isprintable(pBase[i])) {
        printf("");
    } else {
        return 1;
    }
}
    


    return 0;
}