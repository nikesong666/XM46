#ifndef _LOGREGISTER_H
#define _LOGREGISTER_H

#include "UserApp_Type.h"

typedef enum
{
	CYCLE = 0,
	ALM_TRIP,
	ALM_RSEST,
	MODE_CHANGE, 
	TCMS_CHANGE,
	HMI_CHANGE,
	NUMBER_OF_LOGTYPE   
}tLogType;

extern void LogInit(void);
extern void LogProcess(void);

#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
