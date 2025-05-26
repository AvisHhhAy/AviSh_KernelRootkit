
#ifndef __SSDT__H
#define __SSDT__H



#include "defenitions.h"
#include "MemoryHelper.h"


NTSTATUS GetSsdtBase(_Out_ PULONG64 SdtBase);
NTSTATUS GetSsdtsBase(_Out_ PULONG64 SdtsBase);
NTSTATUS GetSSDTFunctionAddress(_In_ ULONG index, _In_ PKSERVICE_DESCRIPTOR_TABLE SdtBase, _Out_ PULONG64 functionAddress);
NTSTATUS ConvertForServiceTable(_In_ ULONG64 SdtBase, _In_ ULONG64 kernelOffset, _Out_ PDWORD TableNewOffset);
NTSTATUS InitializeSSDTHook();
NTSTATUS SystemServiceDTHook(PVOID HookingFunction, ULONG Tag);



//NTSTATUS SystemServiceDTHook(PVOID HookingFunction, ULONG Tag) {



#endif // !__SSDT__H