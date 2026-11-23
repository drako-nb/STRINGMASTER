#pragma once
#include <Windows.h>

int pe_parser(char* pBase,DWORD peOffset,int architecture, PIMAGE_OPTIONAL_HEADER32 opt32, PIMAGE_OPTIONAL_HEADER64 opt64);