#include <cstddef>
#include <string>
#include <windows.h>
#include <cctype>
#include <vector>


struct FoundString {
    size_t offset;
    std::string value;
    std::string category;
};

bool isprintable(unsigned char byte) {
    return std::isprint(byte) != 0;
}


int string_extractor(char* pBase, LARGE_INTEGER size,std::vector<FoundString>& ascii_strings,std::vector<FoundString>& utf16_strings,int min_len){


//ASCII
int count = 0;
std::string buffer = ""; 
size_t hex = 0;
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
            ascii_strings.push_back({hex, buffer,""});
        }
        count = 0;
        buffer = "";
    }
}   
    if(count >= min_len){
            ascii_strings.push_back({hex, buffer,""});}
        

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
            utf16_strings.push_back({hex, buffer, ""});
        }
        count = 0;
        buffer = "";
    }   
    
}
if(count >= min_len){
            utf16_strings.push_back({hex, buffer, ""});}

            
return 0;
}