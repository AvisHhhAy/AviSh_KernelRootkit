#ifndef __MEMORYHELPER__H__
#define __MEMORYHELPER__H__
#endif // !__MEMORYHELPER__H__

#include"defenitions.h"
#include <intrin.h>



NTSTATUS GetKernelBase(PULONG pSize , PVOID *base);
PVOID GetTextSectionOfSystemModule(PVOID ModuleBaseAddress, ULONG* TextSectionSize);
PVOID FindUnusedMemory(BYTE* SearchSection, ULONG SectionSize, SIZE_T NeededLength);
static PIMAGE_SECTION_HEADER GetSectionHeaderFromName(PVOID ModuleBaseAddress, const char* SectionName);


VOID EnableWP();
VOID DisableWP();