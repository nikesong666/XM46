#ifndef  _SDT_V2
#define  _SDT_V2

#include "UserApp_Type.h"
#define SDT_VER									0x02
#define SMI1                    0x11070C
#define SMI2                    0x12070C

uint32_t checkSafeyCode(u32 SMI, u8 *pbuf, u16 len);

#endif
