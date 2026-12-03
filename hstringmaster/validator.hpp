#pragma once
#include <Windows.h>

int validator(HANDLE hFile, int* outArchitecture,char** outPBase, HANDLE* outHMapping, DWORD* outPeOffset,PIMAGE_OPTIONAL_HEADER32* outOpt32, PIMAGE_OPTIONAL_HEADER64* outOpt64,LARGE_INTEGER* outSize);
