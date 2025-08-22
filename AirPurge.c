/*************************************************************************
**		Include Files																											**
*************************************************************************/
#include <rthw.h>
#include <string.h>
#include <stdlib.h>
#include "UserApp_Include.h"

/*************************************************************************
**		Definition,Const																									**
*************************************************************************/


/*************************************************************************
**		Variable																													**
*************************************************************************/
static AirPurgeTypeDef	AirPurge[NUMBER_OF_AIRPURGES];
static DWORD						AirPurgeFaultTime;
static WORD							AirPurgeRetryCnt;
static WORD							AirPurgeRetryTime;

/*************************************************************************
**		Function																													**
*************************************************************************/

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void AirPurgeLoadParameters (void);

/*************************************************************************
* Function Name	:	AirPurgeInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AirPurgeInit(void)
{
	BYTE id;

	AirPurgeLoadParameters();

	for(id = 0;id < NUMBER_OF_AIRPURGES; id++)
	{
		AirPurge[id].Command.Output	= DISABLE;
		AirPurge[id].NewState			= DISABLE;
	}
	ResetAirPurgeFaults();
}

/*************************************************************************
* Function Name	:	ResetFaultsFreshFan
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetAirPurgeFaults(void)
{
	BYTE id;

	for(id = 0; id < NUMBER_OF_AIRPURGES; id++)
	{
 		// Reset Counters
		ClearFaultCounters(&AirPurge[id].Feedback.Fault);
		ClearFaultCounters(&AirPurge[id].NoFeedback.Fault);

		ClearPermanetFaultCounters(&AirPurge[id].Feedback.PermanetFault);			
		
		ResetElementFault(&AirPurge[id].Feedback,0);
		ResetElementFault(&AirPurge[id].NoFeedback,0);	

	}
}
/*************************************************************************
* Function Name	:	AirPurgeProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AirPurgeProcess (void)
{

	AirPurgeLoadParameters();

	if((GetDigitalInput(DI_UNIT1_EFM1_FBK))||(GetDigitalInput(DI_UNIT1_EFM2_FBK)))
	{
		AirPurge[AIR1].Command.Output	= AirPurge[AIR1].NewState;
	}
	else
	{
		AirPurge[AIR1].Command.Output	= DISABLE;
	}	
		
}
/*************************************************************************
* Function Name	:	SetAirPurgeSpeedRequest
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetAirPurgeSpeedRequest (tAirPurgeId id,tAPSpeed request)
{	
	if(request >= NUMBER_OF_AP_SPEED) 
	{
		request = AP_STOP;
	}

	if(request == AP_STOP)
	{
		AirPurge[id].NewState = DISABLE;
	}
	else if(request == AP_OFF)
	{
		AirPurge[id].NewState = DISABLE;
	}
	else if(request == AP_RUN)
	{
		AirPurge[id].NewState = ENABLE;
	}
}

/*************************************************************************
* Function Name	:	AirPurgeGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool AirPurgeGetAlarms (tAlarmsID id)
{
	bool ft = false;
	
	switch (id)
	{
		case AP1_RUN_FT:
			ft = ((AirPurge[AIR1].Feedback.Fault.Event)?(true):(false));	
			break;

		case AP1_RUN_LK_FT:
			ft = ((AirPurge[AIR1].Feedback.PermanetFault.Event)?(true):(false)); 
			break;

		default:
			ft = (false);
			break;
	}
	return ft;
}

/*************************************************************************
* Function Name	:	AirPurgeTimeManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void AirPurgeTimeManagement(void)
{
	BYTE id;

	UpdateAirPurge();
	
	if(FaultReset() != DISABLE)
	{
		ResetAirPurgeFaults();
	}
	else
	{		
		for(id = 0; id < NUMBER_OF_AIRPURGES; id++)
		{
			FBKFaultDetect(DISABLE, ENABLE, AirPurge[id].Command.Output, AirPurge[id].RealDO, &AirPurge[id].Feedback, &AirPurge[id].NoFeedback, AirPurgeFaultTime);
		
			SetElementPermanentFault(&AirPurge[id].Feedback,AirPurgeRetryCnt,AirPurgeRetryTime,0);
			
			UpdateTimer(&AirPurge[id].Feedback.PermanetFault.Timer);
		}
	}
}

void UpdateAirPurge(void)
{
	static BYTE RetryCnt[NUMBER_OF_AIRPURGES] = {0};
	
	AirPurge[AIR1].Feedback.Input = ((GetDigitalInput(DI_AIR_PURE_FBK)== true)?(ENABLE):(DISABLE));

	if(AirPurge[AIR1].Feedback.Fault.Event && !AirPurge[AIR1].Feedback.PermanetFault.Event)
	{
		RetryCnt[AIR1]++;
		
		if(RetryCnt[AIR1]<10)
		{
			SetDigitalOutput(DO_UNIT1_AIR_PURGE, false);
		}
		else if (RetryCnt[AIR1]>=10)
		{
			ResetElementFault(&AirPurge[AIR1].Feedback,0);	
			RetryCnt[AIR1] = 0;
		}
		else
		{
			SetDigitalOutput(DO_UNIT1_AIR_PURGE, AirPurge[AIR1].Command.Output);
		}
	}
	else
	{	
		SetDigitalOutput(DO_UNIT1_AIR_PURGE, AirPurge[AIR1].Command.Output);
		//SetDigitalOutput(DO_UNIT1_AIR_PURGE, true);
	}
	
	
	AirPurge[AIR1].RealDO = ((GetDigitalOutput(DO_UNIT1_AIR_PURGE)== true)? (ENABLE):(DISABLE));
}

/*************************************************************************
* Function Name	:	AirPurgeLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void AirPurgeLoadParameters (void)
{
	static bool ParmInited = false;

	if(ParamIsParamValueChange()||!ParmInited)
	{
		ParmInited = true;
#if DEBUG
		AirPurgeFaultTime = 20;
#else
		AirPurgeFaultTime = 28800;
#endif
		AirPurgeRetryCnt = 3 /* */;
		AirPurgeRetryTime = 10 /* */;
	}
}


/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
