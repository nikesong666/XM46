
#ifndef _VERSION_H
#define _VERSION_H

#include "UserApp_Type.h"

typedef struct
{
	BYTE    v;              ///< 'v' part of the version
	BYTE    x;              ///< 'x' part of the version
	BYTE    y;              ///< 'y' part of the version
	BYTE    z;              ///< 'z' part of the version
	DWORD   buildId;        ///< automatically generated build identifier
} tSwVersion;

typedef struct
{
	BYTE    X;              ///< 'X' part of the product code
	WORD    yyy;            ///< 'yyy' part of the product code
	DWORD   zzzzz;          ///< 'zzzzz' part of the product code
	BYTE    issue;          ///< Issue/revision/edition number
} tProductCode;

extern bool GetSwVersion (tSwVersion * version);
extern bool GetSwCode (tProductCode * code);
extern DWORD GetFirmwareVersion(BYTE id);
#endif
/***************************************************************************/
/*    End of file */
/***************************************************************************/
