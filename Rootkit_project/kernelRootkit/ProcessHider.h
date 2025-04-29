#pragma once
#ifndef PROCESS_HIDER_H
#define PROCESS_HIDER_H

#include "defenitions.h"

#define MAX_HIDDEN_PROCESSES 32



// Extern declaration so the array is accessible in other files
extern PEPROCESS HiddenProcesses[MAX_HIDDEN_PROCESSES];
extern int HiddenProcessCount;

// Function declarations
NTSTATUS Process_AddHiddenProcesses(PEPROCESS Process);
NTSTATUS Process_RemoveHiddenProcesses(ULONG ProcessId);
VOID Process_PrintHiddenProcesses();
//VOID ListHiddenProcesses(); // Debugging function (optional)

#endif // PROCESS_HIDER_H
