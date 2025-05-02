#ifndef __MEMORYHELPER__H__
#define __MEMORYHELPER__H__
#endif // !__MEMORYHELPER__H__

#include"defenitions.h"
#include <intrin.h>



NTSTATUS GetKernelBase(PULONG pSize , PVOID *base);
VOID EnableWP();
VOID DisableWP();