/*++

Module Name:

    public.h

Abstract:

    This module contains the common declarations shared by driver
    and user applications.

Environment:

    user and kernel

--*/

//
// Define an Interface Guid so that apps can find the device and talk to it.
//

DEFINE_GUID (GUID_DEVINTERFACE_kernelRootkit,
    0x4f3aa3ef,0x2a14,0x4650,0x86,0x75,0xd4,0x93,0x3a,0x73,0xbb,0xde);
// {4f3aa3ef-2a14-4650-8675-d4933a73bbde}
