#include "SSDT.h"


NTSTATUS GetSsdtBase(_Out_ PULONG64 SdtBase) {
	ULONG64 kernelBase;
	if (GetKernelBase(NULL, (PVOID)&kernelBase) != STATUS_SUCCESS) {
		DbgPrint("[-] couldn't resolve kernel base address\n");
		return STATUS_NOT_FOUND;
	}
	*SdtBase = (ULONG64)kernelBase + SERVICE_DESCRIPTOR_TABLE_RVA;
	return STATUS_SUCCESS;
}

NTSTATUS GetSsdtsBase(_Out_ PULONG64 SdtsBase) {
	ULONG64 kernelBase;
	if (GetKernelBase(NULL, (PVOID)&kernelBase) != STATUS_SUCCESS) {
		DbgPrint("[-] couldn't resolve kernel base address\n");
		return STATUS_NOT_FOUND;
	}
	*SdtsBase = (ULONG64)kernelBase + SERVICE_DESCRIPTOR_TABLE_SHADOW_RVA;
	return STATUS_SUCCESS;
}

extern PVOID g_OriginalFunction; 


NTSTATUS GetSSDTFunctionAddress(_In_ ULONG index, _In_ ULONG64 SdtBase, _Out_ PULONG64 functionAddress)
{
    if (!SdtBase)
        return STATUS_NOT_FOUND;

    PULONG32 ServiceTable = ((PKSERVICE_DESCRIPTOR_TABLE)SdtBase)->ServiceTableBase;
    DWORD relative = ServiceTable[index*sizeof(DWORD)];
    relative >>= 4;

    *functionAddress = (ULONG64)ServiceTable + (ULONG64)relative;
	return STATUS_SUCCESS;
}


//NTSTATUS HookSSDTEntry(ULONG index, PVOID newFunction, ULONG64 SdtBase)
//{
//    if (!SdtBase || !newFunction)
//        return STATUS_INVALID_PARAMETER;
//
//    ULONG64 newOffset = ((ULONG64)newFunction - (ULONG64)SdtBase);
//    DWORD TableNewOffset = (DWORD)(newOffset << 4); // Store as << 4 (reverse of sar 4)
//
//    DisableWP(); // You must implement DisableWP/EnableWP
//    PULONG64 Servicetable = ((PKSERVICE_DESCRIPTOR_TABLE)SdtBase)->ServiceTableBase;
//
//    // Save original function before hooking
//    DWORD orig = Servicetable[index*sizeof(DWORD)];
//    g_OriginalFunction = (PUCHAR)SdtBase + (orig >> 4);
//
//    Servicetable[index*sizeof(DWORD)] = newOffset;
//    EnableWP();
//
//    return TRUE;
//}
//
