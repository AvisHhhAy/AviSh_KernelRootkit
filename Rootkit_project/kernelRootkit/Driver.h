/*++

Module Name:

    driver.h

Abstract:

    This file contains the driver definitions.

Environment:

    Kernel-mode Driver Framework

--*/
#ifndef __DRIVER__H

#define __DRIVER__H




# include <initguid.h>

# include "defenitions.h"
# include "trace.h"
# include "ioctl.h"
# include "dkom.h"
# include "SSDT.h" 
# include "keyLogger.h"
EXTERN_C_START



#define DEVICE_NAME     L"\\Device\\RootkitDevice"
#define SYMLINK_NAME    L"\\DosDevices\\RootkitLink"


 extern volatile BOOLEAN g_Unloading;

EXTERN_C_END

#endif // !__DRIVER__H
