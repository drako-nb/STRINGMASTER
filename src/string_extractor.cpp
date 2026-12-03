#include <cstddef>
#include <string>
#include <windows.h>
#include <cctype>



bool isprintable(unsigned char byte) {
    return std::isprint(byte) != 0;
}


int string_extractor(char* pBase,LARGE_INTEGER size, int min_len){


//ASCII
int count = 0;
std::string buffer = ""; 
size_t hex;
for (size_t i = 0; i < size.QuadPart; i++) {
    if (isprintable(pBase[i])) {
        if (count == 0) {
            hex = i;
        }
        count++;
        buffer.push_back(pBase[i]);
        }
     
    else {
        if(count >= min_len){
            printf("offset: %zu   %s\n",hex,buffer.c_str());
        }
        count = 0;
        buffer = "";
    }
}   
    if(count >= min_len){
            printf("offset: %zu   %s\n",hex,buffer.c_str());}
        

//UTF-16LE 2byte for char
count = 0;
buffer = ""; 
for (size_t i = 0; i < (size.QuadPart - 1); i++) {
    if (isprintable(pBase[i]) && pBase[i+1] == 0) {
        if (count == 0) {
        hex = i;
        }
        count++;
        buffer.push_back(pBase[i]);
        i+=1;
        }
     
    else {
        if(count >= min_len){
            printf("offset: %zu   %s\n",hex,buffer.c_str());
        }
        count = 0;
        buffer = "";
    }   
    if(count >= min_len){
            printf("offset: %zu   %s\n",hex,buffer.c_str());}

    
}
return 0;
}