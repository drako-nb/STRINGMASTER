#include <iostream>
#include <string>
#include <Windows.h>


HANDLE file_reader(int argc, const char *argv[]) {

  if (argc <= 1) {
    printf("INSERT THE PE FILE YOU WANT TO ANALIZE \n");
    return INVALID_HANDLE_VALUE;  
  }

  LPCSTR dir = argv[1];
  HANDLE hFile = CreateFileA(dir, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (hFile == INVALID_HANDLE_VALUE) {
    printf("sorry but i cant open this file\n");
    return INVALID_HANDLE_VALUE;
  }

  printf("file opened with success\n");

  return hFile;
}