#include <Windows.h>
#include <stdio.h>

int validator(HANDLE hFile) {
//mapping the file
  HANDLE hMapping = CreateFileMappingA(hFile, NULL, PAGE_READONLY, 0, 0, NULL);
  if (!hMapping) {
    printf("error with the mapping");
    return 1;
  }

  LPVOID pBase = MapViewOfFile(hMapping, FILE_MAP_READ, 0, 0, 0);
  if (!pBase) {
    printf("error in mapping memoriy\n");
    CloseHandle(hMapping);
    return 1;
  }
//verify the MZ signature
  PIMAGE_DOS_HEADER imageDosHeader = (PIMAGE_DOS_HEADER) pBase;
  if (imageDosHeader -> e_magic != IMAGE_DOS_SIGNATURE) {
    printf("the program have a different signature");
    UnmapViewOfFile(pBase);
    CloseHandle(hMapping);
    return 1;
  }


  
  UnmapViewOfFile(pBase);
  CloseHandle(hMapping);
  return 0;
}