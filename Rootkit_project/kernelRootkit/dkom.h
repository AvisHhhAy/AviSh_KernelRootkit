#ifndef __DKOM__H__
#define __DKOM__H__

#endif 
#include "defenitions.h"
#include "processHider.h"

#define offsetof(st, m) \
    ((SIZE_T)&(((st *)0)->m))


NTSTATUS DKHidingProcess(ULONG64 pId, BOOL isStrict);

NTSTATUS DKTest();