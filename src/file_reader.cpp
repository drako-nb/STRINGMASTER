#include <iostream>
#include <string>
#include <Windows.h>


int file_reader(int argc, const char *argv[]){

        if (argc <= 1)
    {
        printf("INSERT THE PE FILE YOU WANT TO ANALIZE ");
        return 0;
    }


    LPCSTR dir = argv[1];
    HANDLE hFile = CreateFileA(dir,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        printf("sorry but i cant open this file");
        return 1;
    }
    
    printf("file opened with succes");

    char buffer[1024];
    DWORD bytesread;
    BOOL ReadF;
    while ((ReadF = ReadFile(hFile,buffer,sizeof(buffer),&bytesread,NULL)) && bytesread > 0)
    {
        fwrite(buffer, 1, bytesread, stdout);
    }

    if (!ReadF)
    {
        CloseHandle(hFile);
        return 1;
    }
    
    


    CloseHandle(hFile);
    

    return 0;
}