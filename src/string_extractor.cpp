#include <string>
#include <windows.h>
#include <cctype>

bool isprintable(unsigned char byte) {
    return std::isprint(byte) != 0;
}

int string_extractor(char* pBase,LARGE_INTEGER size){
//ASCII
int count = 0;
std::string buffer = ""; 
for (size_t i = 0; i < size.QuadPart; i++) {
    if (isprintable(pBase[i])) {
        count++;
        buffer.push_back(pBase[i]);
        }
     
    else {
        if(count >= 4){
            printf(" %s",buffer.c_str());
        }
        count = 0;
        buffer = "";
    }
}   if(count >= 4){
            printf(" %s",buffer.c_str());}
        


            
    

    return 0;
}