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


/****************************************************************************
    Variables
****************************************************************************/
static EvaporatorTypeDef	Exhaust;
static tEvapSpeed 			Cmd_Req_Exh;
static BYTE  				ExhRetryCnt[NUMBER_OF_SPEED] = {0};
static DWORD				ExhFBKFaultTime = 0;
static DWORD				ExhCBFaultTime = 0; 
static DWORD				ExhOTFaultTime = 0; 
static DWORD				ExhFBKRetryCount = 0;
static DWORD				ExhFBKRetryTime = 0;
static DWORD				ExhFBKDisconectTime = 0;
/*************************************************************************
**		Function																													**
*************************************************************************/
void ExhaustInit (void);
void ResetExhaustFaults(void);
void ExhaustProcess (void);
void SetExhSpeedRequest (tEvapSpeed request);
bool ExhGetAlarms(tExhAlarmsID id);
void ExhasutTimeManagement(void);
/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void UpdateExhaust(void);
static void ExhaustLoadParameters (void);
static void ExhaustCmdUpdate(tSFMId id);

/*************************************************************************
* Function Name	:	ExhaustInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ExhaustInit (void)
{
    BYTE FbkIndx = 0;
	ExhaustLoadParameters();
	// Reset Counters
	for(FbkIndx=0; FbkIndx<NUMBER_OF_SPEED; FbkIndx++)
	{
		Exhaust.NewState[FbkIndx] = DISABLE;
		Exhaust.Command[FbkIndx].Output = DISABLE;
		ClearFaultCounters(&Exhaust.ConnectorFBK[FbkIndx].Fault);
		ClearFaultCounters(&Exhaust.NoConnectorFBK[FbkIndx].Fault);
		ClearPermanetFaultCounters(&Exhaust.ConnectorFBK[FbkIndx].PermanetFault);
	}
	ClearFaultCounters(&Exhaust.CircuitBreaker.Fault);
    ClearFaultCounters(&Exhaust.Thermostat.Fault);
}

/*************************************************************************
* Function Name	:	ExhaustInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ExhaustProcess (void)
{
	ExhaustLoadParameters();
	switch (Cmd_Req_Exh)
	{
	case EFM_STOP:
	default:
		Exhaust.Command[NORM].Output = DISABLE;
		Exhaust.Command[EMER].Output = DISABLE;
		break;

	case EFM_EMER:
		Exhaust.Command[NORM].Output = DISABLE;
		Exhaust.Command[EMER].Output = ENABLE;
		break;

	case EFM_NORMAL:
		Exhaust.Command[NORM].Output = ENABLE;
		Exhaust.Command[EMER].Output = DISABLE;
		break;
	}  
}


/*************************************************************************
* Function Name	:	UpdateExhaust
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void UpdateExhaust(void)
{
	static bool Cmd[2] = {false};
	Exhaust.CircuitBreaker.Input 	  = ((GetDigitalInput(DI_UNIT1_EXH_CB)== true)?(ENABLE):(DISABLE));
	Exhaust.Thermostat.Input 		    = ENABLE;//((GetDigitalInput(DI_UNIT1_EXH_OT)== true)?(ENABLE):(DISABLE));
	Exhaust.ConnectorFBK[NORM].Input  = ((GetDigitalInput(DI_UNIT1_EXH_FBK)== true)?(ENABLE):(DISABLE));
	Exhaust.ConnectorFBK[EMER].Input  = ((GetDigitalInput(DI_UNIT1_EXH_EMG_FBK)== true)?(ENABLE):(DISABLE));  
			
	if((MODE_EMER_VENT != ModesGetMode()) && (MODE_SELFTEST != ModesGetMode()))
	{
		Cmd[EMER] = Exhaust.Command[EMER].Output;

		//****SFM1 NORMAL****//
		if(Exhaust.ConnectorFBK[NORM].Fault.Event && !Exhaust.ConnectorFBK[NORM].PermanetFault.Event)
		{
			ExhRetryCnt[NORM]++;
			
			if(ExhRetryCnt[NORM]<ExhFBKDisconectTime)
			{
				Cmd[NORM] = false;
			}
			else
			{
				ResetElementFault(&Exhaust.ConnectorFBK[NORM],0);	
				ExhRetryCnt[NORM] = 0;
			}
		}
		else
		{	
			Cmd[NORM] = Exhaust.Command[NORM].Output;
		}
	}
	else
	{
		Cmd[NORM] = Exhaust.Command[NORM].Output;
		//****EXFM EMER****//
		if(Exhaust.ConnectorFBK[EMER].Fault.Event && !Exhaust.ConnectorFBK[EMER].PermanetFault.Event)
		{
			ExhRetryCnt[EMER]++;
			
			if(ExhRetryCnt[EMER]<10)
			{
				Cmd[EMER] = false;
			}
			else
			{
				ResetElementFault(&Exhaust.ConnectorFBK[EMER],0);	
				ExhRetryCnt[EMER] = 0;
			}
		}
		else
		{	
			Cmd[EMER] = Exhaust.Command[EMER].Output;		
		}	
	}
	
	SetDigitalOutput(DO_EXFM,  	   Cmd[NORM]);
	SetDigitalOutput(DO_EXFM_EMER, Cmd[EMER]);
	
	Exhaust.RealDO[NORM] = ((GetDigitalOutput(DO_EXFM)== true)? (ENABLE):(DISABLE));
	Exhaust.RealDO[EMER] = ((GetDigitalOutput(DO_EXFM_EMER)== true)? (ENABLE):(DISABLE));		
}

/*************************************************************************
* Function Name	:	ExhasutTimeManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ExhasutTimeManagement(void)
{	
	static bool Inb;
	
	UpdateExhaust();	
		
	if(FaultReset()!=DISABLE)
	{
		ResetExhaustFaults();
	}
	else
	{
		//==========================================================
		if(Exhaust.CircuitBreaker.Input == DISABLE )
		{
			SetElementFault(&Exhaust.CircuitBreaker,ExhOTFaultTime);
		}
		else
		{
			ResetElementFault(&Exhaust.CircuitBreaker,5);
		}
		//==========================================================
		if(Exhaust.Thermostat.Input == DISABLE )
		{
			SetElementFault(&Exhaust.Thermostat, ExhOTFaultTime);
		}
		else
		{
			ResetElementFault(&Exhaust.Thermostat,5);
		}
		//==========================================================
		if(Exhaust.CircuitBreaker.Input || Exhaust.Thermostat.Input)
		{
			Inb = DISABLE;
		}
		else
		{
			Inb = ENABLE;
		}
		FBKFaultDetect(Inb,     ENABLE, Exhaust.Command[NORM].Output, Exhaust.RealDO[NORM], &Exhaust.ConnectorFBK[NORM], &Exhaust.NoConnectorFBK[NORM], ExhFBKFaultTime);
		FBKFaultDetect(DISABLE, ENABLE, Exhaust.Command[EMER].Output, Exhaust.RealDO[EMER], &Exhaust.ConnectorFBK[EMER], &Exhaust.NoConnectorFBK[EMER], ExhFBKFaultTime);
			
		SetElementPermanentFault(&Exhaust.ConnectorFBK[NORM],ExhFBKRetryCount, ExhFBKRetryTime, 0);
		SetElementPermanentFault(&Exhaust.ConnectorFBK[EMER],ExhFBKRetryCount, ExhFBKRetryTime, 0);
	
		UpdateTimer(&Exhaust.ConnectorFBK[NORM].PermanetFault.Timer);
		UpdateTimer(&Exhaust.ConnectorFBK[EMER].PermanetFault.Timer);	
	}
	
}
/*************************************************************************
* Function Name	:	ResetExhaustFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void ResetExhaustFaults(void)
{
	BYTE FbkIndx = 0;
		// Reset Counters
	for(FbkIndx=0; FbkIndx<NUMBER_OF_SPEED; FbkIndx++)
	{
		ClearFaultCounters(&Exhaust.ConnectorFBK[FbkIndx].Fault);
		ClearFaultCounters(&Exhaust.NoConnectorFBK[FbkIndx].Fault);
		ClearPermanetFaultCounters(&Exhaust.ConnectorFBK[FbkIndx].PermanetFault);
	}
	ClearFaultCounters(&Exhaust.CircuitBreaker.Fault);
    ClearFaultCounters(&Exhaust.Thermostat.Fault);
}


/*************************************************************************
* Function Name	:	ExhaustLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void ExhaustLoadParameters(void)
{
	static bool ParmInited = false;

	if(ParamIsParamValueChange()||!ParmInited)
	{
		ParmInited = true;
	
		ExhFBKFaultTime = 4.0f;    
		ExhCBFaultTime = 10; 
		ExhOTFaultTime = 30;
		ExhFBKRetryCount = 6;
		ExhFBKRetryTime = 10;
		ExhFBKDisconectTime = 5;
	}	
}

/*************************************************************************
* Function Name	:	SetExhSpeedRequest
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetExhSpeedRequest (tEvapSpeed request)
{
	if (request >= NUMBER_OF_EFM_SPEED) 
	{
		request = EFM_STOP;
	}

	if(request == EFM_STOP )
	{
		Cmd_Req_Exh = EFM_STOP;
	}
	else 
	{
		if(EFM_EMER == request)
		{
			Cmd_Req_Exh = EFM_EMER;
		}
		else if(EFM_NORMAL == request)
		{

			Cmd_Req_Exh = EFM_NORMAL;
		}
	}
	
	if(Cmd_Req_Exh == EFM_EMER)
	{
		Exhaust.NewState[NORM] = DISABLE; 
		Exhaust.NewState[EMER] = ENABLE; 
	}
	else if(Cmd_Req_Exh == EFM_NORMAL)
	{
		Exhaust.NewState[NORM] = ENABLE; 
		Exhaust.NewState[EMER] = DISABLE; 
	}	
	else
	{
		Exhaust.NewState[NORM] = DISABLE; 
		Exhaust.NewState[EMER] = DISABLE; 
	}	
}

/*************************************************************************
* Function Name	:	EvapGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool ExhGetAlarms(tExhAlarmsID id)
{
	switch (id)
	{
	case EXH_CB:
		return(Exhaust.CircuitBreaker.Fault.Event?true:false);
	case EXH_OT:
		return(Exhaust.Thermostat.Fault.Event?true:false);
	case EXH_FBK_EMG:
		return (Exhaust.ConnectorFBK[EMER].Fault.Event?(true):(false));
	case EXH_EMG_FBK_LOCK:
		return (Exhaust.ConnectorFBK[EMER].PermanetFault.Event?(true):(false));
	case EXH_FBK_NORM:
		return (Exhaust.ConnectorFBK[NORM].Fault.Event?(true):(false));
	case EXH_NMOR_FBK_LOCK:
		return (Exhaust.ConnectorFBK[NORM].PermanetFault.Event?(true):(false));
	case EXH_ANY_FLT:
		return false; 
	default:
		return false; 
	}

}
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
