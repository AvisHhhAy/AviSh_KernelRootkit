# include "MemoryHelper.h"



NTSTATUS GetKernelBase(PULONG pSize , PVOID *pBase )
{
    ULONG bytes = 0;
    ZwQuerySystemInformation(SystemModuleInformation, NULL, 0, &bytes);
    if (!bytes)
        return STATUS_UNSUCCESSFUL;

    PRTL_PROCESS_MODULES modules = (PRTL_PROCESS_MODULES)ExAllocatePoolWithTag(NonPagedPool, bytes, 'kmem');
    if (!modules)
        return STATUS_UNSUCCESSFUL;

    if (!NT_SUCCESS(ZwQuerySystemInformation(SystemModuleInformation, modules, bytes, &bytes)))
    {
        ExFreePoolWithTag(modules, 'kmem');
        return STATUS_UNSUCCESSFUL;
    }

    *pBase = modules->Modules[0].ImageBase;
    if (pSize)
        *pSize = modules->Modules[0].ImageSize;

    ExFreePoolWithTag(modules, 'kmem');
    return STATUS_SUCCESS;
}


VOID DisableWP()
{
    
    __writecr0(__readcr0() & ~0x10000);
}


VOID EnableWP()
{
    __writecr0(__readcr0() | 0x10000);
}



static PIMAGE_SECTION_HEADER GetSectionHeaderFromName(PVOID ModuleBaseAddress, const char* SectionName) {
	if (ModuleBaseAddress == NULL || SectionName == NULL) {
		return NULL;
	}
	PIMAGE_DOS_HEADER DosHeader = (PIMAGE_DOS_HEADER)(ModuleBaseAddress);
	PIMAGE_NT_HEADERS NtHeader = (PIMAGE_NT_HEADERS)((ULONG64)ModuleBaseAddress + DosHeader->e_lfanew);
	PIMAGE_SECTION_HEADER CurrentSection = IMAGE_FIRST_SECTION(NtHeader);
	for (ULONG sectioni = 0; sectioni < NtHeader->FileHeader.NumberOfSections; ++sectioni) {
		if (strcmp((char*)CurrentSection->Name, SectionName) == 0) {
			return CurrentSection;
		}
		++CurrentSection;
	}
	return NULL;
}


 PVOID GetTextSectionOfSystemModule(PVOID ModuleBaseAddress, ULONG* TextSectionSize) {
	PIMAGE_SECTION_HEADER TextSectionBase = NULL;
	if (ModuleBaseAddress == NULL) {
		return NULL;
	}
	TextSectionBase = GetSectionHeaderFromName(ModuleBaseAddress, ".text");
	if (TextSectionBase == NULL) {
		return NULL;
	}

	if (TextSectionSize != NULL) {
		*TextSectionSize = TextSectionBase->Misc.VirtualSize;
	}
	return (PVOID)((ULONG64)ModuleBaseAddress + TextSectionBase->VirtualAddress);
}


 PVOID FindUnusedMemory(BYTE* SearchSection, ULONG SectionSize, SIZE_T NeededLength) {
	 for (ULONG sectioni = 0, sequencecount = 0; sectioni < SectionSize; sectioni++) {
		 if (SearchSection[sectioni] == 0x90 || SearchSection[sectioni] == 0xCC) {
			 sequencecount++;
		 }
		 else {
			 sequencecount = 0;  
		 }
		 if (sequencecount == NeededLength) {
			 return (PVOID)((ULONG64)SearchSection + sectioni - NeededLength + 1);  // Get starting address of the matching sequence
		 }
	 }
	 return NULL;
 }


