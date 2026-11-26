#include <Windows.h>
#include <minwindef.h>
#include <stdio.h>


//checking that is not in DOS mode
int validator(HANDLE hFile, int* outArchitecture,char** outPBase, HANDLE* outHMapping, DWORD* outPeOffset,PIMAGE_OPTIONAL_HEADER32* outOpt32, PIMAGE_OPTIONAL_HEADER64* outOpt64) {

  LARGE_INTEGER size;
  if (!GetFileSizeEx(hFile, &size)) {
    printf("error getting file size\n");
    return 1;
}
//mapping the file
  HANDLE hMapping = CreateFileMappingA(hFile, NULL, PAGE_READONLY, 0, 0, NULL);
  if (!hMapping) {
    printf("error with the mapping\n");
    return 1;
  }
  
  char* pBase;
  pBase = static_cast<char *>(MapViewOfFile(hMapping, FILE_MAP_READ, 0, 0, 0));

  if (!pBase) {
    printf("error in mapping memoriy\n");
    CloseHandle(hMapping);
    return 1;
  }
  
  if ((ULONGLONG)size.QuadPart < sizeof(IMAGE_DOS_HEADER)) {
    printf("file too small\n");
    UnmapViewOfFile(pBase);
    CloseHandle(hMapping);
    return ERROR_BAD_EXE_FORMAT;
}
//verify the MZ signature
  PIMAGE_DOS_HEADER imageDosHeader = (PIMAGE_DOS_HEADER) pBase;
  if (imageDosHeader -> e_magic != IMAGE_DOS_SIGNATURE) {
    printf("the program have a different signature\n");
    UnmapViewOfFile(pBase);
    CloseHandle(hMapping);
    return 1;
  }

  
//get pe header offset
  DWORD peOffset = imageDosHeader->e_lfanew;
  printf("offset: %lx\n", peOffset);
  if (peOffset >= size.QuadPart || peOffset < sizeof(IMAGE_DOS_HEADER)) {
    UnmapViewOfFile(pBase);
    CloseHandle(hMapping);
    return ERROR_BAD_EXE_FORMAT;
}


  

//get PE header
  IMAGE_NT_HEADERS* ntHeaders = (IMAGE_NT_HEADERS*)(pBase + peOffset);
//range
  if ((ULONGLONG)peOffset + sizeof(IMAGE_NT_HEADERS) > (ULONGLONG)size.QuadPart) {
    UnmapViewOfFile(pBase);
    CloseHandle(hMapping);
    return ERROR_BAD_EXE_FORMAT;
}
//validate PE signature
  if (ntHeaders->Signature != 0x00004550) {  // "PE\0\0"
    UnmapViewOfFile(pBase);
    CloseHandle(hMapping);
    return ERROR_BAD_EXE_FORMAT;
}


  //32bit or 64
  PIMAGE_OPTIONAL_HEADER32 opt32 = (PIMAGE_OPTIONAL_HEADER32)&ntHeaders->OptionalHeader;
  PIMAGE_OPTIONAL_HEADER64 opt64 = (PIMAGE_OPTIONAL_HEADER64)&ntHeaders->OptionalHeader;
  if (opt32 -> Magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC )
  {
    *outArchitecture = 32;
  }
  else if (opt64 -> Magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC)
  {
    *outArchitecture = 64;
  }
  else
  {
  UnmapViewOfFile(pBase);
  CloseHandle(hMapping);
  return 1;
  }
  


  *outPBase = pBase;
  *outHMapping = hMapping;
  *outPeOffset = peOffset;
  *outOpt32 = opt32;
  *outOpt64 = opt64;

  UnmapViewOfFile(pBase);
  CloseHandle(hMapping);
  return 0;
}