#ifndef __DKOM__H__
#define __DKOM__H__

 
#include "defenitions.h"
#include "processHider.h"




NTSTATUS DKHidingProcess(ULONG64 pId, BOOL isStrict);

NTSTATUS DKTest();

#endif