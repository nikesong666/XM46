#ifndef _APPTOOLS_H
#define _APPTOOLS_H

#include "UserApp_Type.h"

typedef union
{
	WORD int_msg;
	BYTE char_msg[2];
}INT_CHAR;

typedef union
{
	DWORD long_msg;
	BYTE char_msg[4];
}LONG_CHAR;

typedef union
{
	FLOAT float_msg;
	BYTE char_msg[4];
}FLOAT_CHAR;

extern BYTE IntToString(WORD int_msg, BYTE *char_msg);
extern BYTE StringToInt(BYTE *char_msg,WORD *int_msg);
extern BYTE LongToString(DWORD long_msg,BYTE *char_msg);
extern BYTE StringToLong(BYTE *char_msg,DWORD *long_msg);
extern BYTE FloatToString(FLOAT float_msg,BYTE *char_msg);
extern BYTE StringToFloat(BYTE *char_msg,FLOAT *float_msg);

extern void wswap (WORD *p);      
extern void dwswap (DWORD *p);  

#endif
