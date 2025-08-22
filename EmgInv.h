
#ifndef _EMGINV_H
#define _EMGINV_H

#include "UserApp_Type.h"
#include "FaultDetection.h"


typedef enum
{
	EMG_OFF = 0,                   ///< Command the emegency inverter to stop
	EMG_ON,//Emer
	NUMBER_OF_EMGINV_SPEED         ///< Number of speed levels. Always last.
} tEmgInvCmd;

typedef enum
{
	EMGINV_CB = 0,
	INV_FB_Flt,
	INV_FB_LOCK_FLT,
	INV_ANY_FLT,
	NUMBER_OF_EGMINV_ALM
} tEmgInvAlarmsID;

typedef struct
{
	OutputTypeDef			Command;  
	InputTypeDef			CircuitBreaker;
	InputTypeDef			RunFbk;
	InputTypeDef			NoRunFbk;
	InputTypeDef			FaultFbk;
	FunctionalState		NewState;
	FunctionalState		RealDO;
} InvTypeDef;

extern void EmgInvInit (void);
extern void ResetEmgInvFaults(void);
extern void EmgInvProcess (void);
extern void SetEmgInvRequest (tEmgInvCmd request);
extern bool EmgInvGetAlarms(tEmgInvAlarmsID id);
extern void EmgInvTimeManagement(void);
extern bool Emgrewaring(void);

#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
