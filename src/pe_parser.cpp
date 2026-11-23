#include <Windows.h>
#include <stdio.h>

int pe_parser(char* pBase,DWORD peOffset,int architecture, PIMAGE_OPTIONAL_HEADER32 opt32, PIMAGE_OPTIONAL_HEADER64 opt64) {



//getting the machine value in IMAGE_NT_HEADERS32
PIMAGE_NT_HEADERS32 pImageNtHeaders32 = (PIMAGE_NT_HEADERS32)(pBase + peOffset);
IMAGE_FILE_HEADER imageFileHeader = pImageNtHeaders32->FileHeader;
WORD Machine = imageFileHeader.Machine;
if (!Machine)
{
    printf("error with open file header...\n");
    return 1;
}
else
{
    printf("the machine: 0x%x\n", Machine);
}

//getting the numberofsection
WORD NumberOfSections = imageFileHeader.NumberOfSections;
if (!NumberOfSections)
{
    printf("error with open file header...\n");
    return 1;
}
else
{
    printf("the number of sections: %hu\n", NumberOfSections);
}
//getting image base
DWORD ImageBase;
if (architecture == 32)
{
    ImageBase = opt32->ImageBase;
} else
{
    ImageBase = opt64->ImageBase;
}

if (!ImageBase)
{
    printf("invalid image base\n");
    return 1;
}
else
{
    printf("image base at: %lu\n",ImageBase);
}


//getting SectionAlignment
DWORD SectionAlignment;
if (architecture == 32)
{
    SectionAlignment = opt32->SectionAlignment;
} else
{
    SectionAlignment = (DWORD)opt64->SectionAlignment;
}
if (!SectionAlignment)
{
    printf("invalid SectionAlignment\n");
    return 1;
}
else
{
    printf("section of aligment at: %lu\n",SectionAlignment);
}


//getting FileAlignment
DWORD FileAlignment;
if (architecture == 32)
{
    FileAlignment = opt32->FileAlignment;
} else
{
    FileAlignment = (DWORD)opt64->FileAlignment;
}
if (!FileAlignment)
{
    printf("invalid filealigment\n");
    return 1;
}
else
{
    printf("file aligment at: %lu\n",FileAlignment);
}








    return 0;
}