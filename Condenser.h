
#ifndef _CONDENSER_H
#define _CONDENSER_H

#include "UserApp_Type.h"


typedef enum
{
	CAP_OFF = 0,                   ///< Command the condenser to stop immediately
	CAP_AUTO,
	//HALF_CAPABLITY,
	FULL_CAPABLITY,                ///< Command the condenser to run at low speed
	NUMBER_OF_CAPABLITY_LEVELS     ///< Number of speed levels. Always last.
} tCapability;

typedef enum
{
	COND1_CBK = 0,      ///< Breaker tripped error
	COND1_FBK_L,
	COND1_FBK_H,      
	COND1_FB_SUC_LOCK,
	COND1_OT,
	COND1_ANY_FLT,      
	COND2_CBK,
	COND2_FBK_L,
	COND2_FBK_H,      
	COND2_FB_SUC_LOCK,
	COND2_OT,
	COND2_ANY_FLT,      
} tCondAlarms;

typedef enum
{
	COND1 = 0,           
	COND2,	
	NUM_OF_COND           ///< Number of heaters. Always last.
} tCondenserId;

typedef struct
{
	OutputTypeDef			Command;
	InputTypeDef			ConnectorFBK;
	InputTypeDef			NoConnectorFBK;
	InputTypeDef			CircuitBreaker;	
	InputTypeDef			Thermostat;	
	FunctionalState			NewState;
	FunctionalState			RealDO;
} CondenserTypeDef;
	
extern void CondenserInit (void);
extern void ResetCondenserFaults(void);
extern void CondenserProcess (void);
extern void CondenserManage(tCondenserId id, tCapability request);
extern bool CondenserGetRunStatus(tCondenserId id);
extern bool CondenserGetAlarms (tCondAlarms Id);
extern void CondenserTimeManagement(void);


#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
