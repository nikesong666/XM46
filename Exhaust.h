#ifndef _EXHAUST_H
#define _EXHAUST_H

#include "UserApp_Type.h"
#include "FaultDetection.h"
#include "Evaporator.h"

typedef enum
{
	EXH_CB = 0,
	EXH_OT,
	EXH_FBK_NORM,
	EXH_FBK_EMG,
	EXH_NMOR_FBK_LOCK,
	EXH_EMG_FBK_LOCK,
	EXH_ANY_FLT,
	NUMBER_OF_EXH_ALM
} tExhAlarmsID;


extern void ExhaustInit (void);
extern void ResetExhaustFaults(void);
extern void ExhaustProcess (void);
extern void SetExhSpeedRequest (tEvapSpeed request);
extern bool ExhGetAlarms(tExhAlarmsID id);
extern void ExhasutTimeManagement(void);

#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
