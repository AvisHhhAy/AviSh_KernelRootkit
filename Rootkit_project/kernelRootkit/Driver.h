/*++

Module Name:

    driver.h

Abstract:

    This file contains the driver definitions.

Environment:

    Kernel-mode Driver Framework

--*/

//# include <ntddk.h>
//# include <wdf.h>
# include <initguid.h>

# include "defenitions.h"
# include "trace.h"
# include "ioctl.h"
# include "dkom.h"
# include "SSDT.h" 
EXTERN_C_START



#define DEVICE_NAME     L"\\Device\\RootkitDevice"
#define SYMLINK_NAME    L"\\DosDevices\\RootkitLink"



EXTERN_C_END
