#ifndef _AIRPURGE_H
#define _AIRPURGE_H

#include "UserApp_Type.h"
#include "FaultDetection.h"

typedef enum
{
	AP_STOP = 0,          
	AP_OFF,                 
	AP_RUN,                
	NUMBER_OF_AP_SPEED    
}tAPSpeed;

typedef enum
{
	AP1_RUN_FT=0,            
	AP2_RUN_FT,
	AP1_RUN_LK_FT,
	AP2_RUN_LK_FT,
}tAlarmsID;

typedef enum
{
	AIR1 = 0,                               
	NUMBER_OF_AIRPURGES        
}tAirPurgeId;

typedef struct
{
	OutputTypeDef			Command;
	InputTypeDef			Feedback;
	InputTypeDef			NoFeedback;	
	FunctionalState   NewState;
	FunctionalState   RealDO;
} AirPurgeTypeDef;


void AirPurgeInit (void);
void ResetAirPurgeFaults(void);
void AirPurgeProcess (void);
void SetAirPurgeSpeedRequest (tAirPurgeId id,tAPSpeed request);
bool AirPurgeGetAlarms (tAlarmsID id);
void AirPurgeTimeManagement(void);
void UpdateAirPurge(void);



#endif
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
