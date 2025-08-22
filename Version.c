/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "uApp.h"
#include "UserApp_Include.h"


/*************************************************************************
**		Definition,Const																									**
*************************************************************************/

/****************************************************************************
    Variables
****************************************************************************/
static tSwVersion   SwVersion =
{
	/* BYTE    v        */  1,
	/* BYTE    x        */  0,
	/* BYTE    y        */  0,
	/* BYTE    z        */  2,
	/* DWORD   buildId  */  0x20250605
};
#if _XM6
	static tProductCode SwCode =
	{
		/* BYTE    X        */  'H',
		/* WORD    yyy      */  '04',
		/* DWORD   zzzzz    */  6948,
		/* BYTE    issue    */  0
	};
#else
	static tProductCode SwCode =
	{
		/* BYTE    X        */  'H',
		/* WORD    yyy      */  '04',
		/* DWORD   zzzzz    */  6403,
		/* BYTE    issue    */  0
	};
#endif
/*************************************************************************
**		Function																													**
*************************************************************************/
bool GetSwVersion(tSwVersion * version);
bool GetSwCode(tProductCode * code);
DWORD GetFirmwareVersion(BYTE id);

/*************************************************************************
* Function Name	:	GetSwVersion
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetSwVersion (tSwVersion * version)
{
	bool result = false;
	
	if(version != NULL)
	{
		version->v          = SwVersion.v;
		version->x          = SwVersion.x;
		version->y          = SwVersion.y;
		version->z          = SwVersion.z;
		version->buildId    = SwVersion.buildId;
		result = true;
	}
	return result;
}
/*************************************************************************
* Function Name	:	GetSwCode
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool GetSwCode (tProductCode * code)
{
	bool result = false;
	
	if(code != NULL)
	{
		code->X		= SwCode.X;
		code->yyy   = SwCode.yyy;
		code->zzzzz = SwCode.zzzzz;
		code->issue = SwCode.issue;
		result = true;
	}
	return result;
}

/*************************************************************************
* Function Name	:	GetFirmwareVersion
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
DWORD GetFirmwareVersion(BYTE id)
{
	DWORD ver = 0;
	switch(id)
	{
		case 1:
		default:
			ver = M35HWVER.SOFT_V_K1;
		break;
		case 2:
			ver = M35HWVER.SOFT_V_K2;
		break;
		case 3:
			ver = M35HWVER.SOFT_V_K3;
		break;	
		case 4:
			ver = M35HWVER.SOFT_V_K4;
		break;			
	}
	return ver;
	
}

/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
