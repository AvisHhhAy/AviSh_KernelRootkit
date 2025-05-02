
#ifndef __SSDT__H__
#define __SSDT__H__

#endif 
#include "defenitions.h"
#include "MemoryHelper.h"


NTSTATUS GetSsdtBase(_Out_ PULONG64 SdtBase);
NTSTATUS GetSsdtsBase(_Out_ PULONG64 SdtsBase);
NTSTATUS GetSSDTFunctionAddress(_In_ ULONG index, _In_ ULONG64 SdtBase, _Out_ PULONG64 functionAddress);
NTSTATUS HookSSDTEntry(ULONG index, PVOID newFunction, ULONG64 SdtBase);


