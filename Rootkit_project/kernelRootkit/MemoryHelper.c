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


//VOID DisableWP()
//{
//    __writecr0(__readcr0() & ~0x10000);
//    _disable();
//}
//
//
//VOID EnableWP()
//{
//    _enable();
//    __writecr0(__readcr0() | 0x10000);
//}


//UNICODE_STRING funcName;
//RtlInitUnicodeString(&funcName, L"KiService");
//PVOID funcAddr = MmGetSystemRoutineAddress(&funcName);

