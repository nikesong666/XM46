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
#define COND_DELAY_STOP_TIME  (20000)


/****************************************************************************
    Variables
****************************************************************************/
static SetTimerTypeDef				Condenser_StopDelay[NUM_OF_COND];
static CondenserTypeDef 			Condenser[NUM_OF_COND];
static DWORD									CondCBFaultTime  = 0;
static DWORD									CondFBKFaultTime = 0;
static DWORD									CondFBKRetryCount= 0;
static DWORD									CondFBKRetryTime = 0;
static DWORD 									CondOTFaultTime  = 0;
static DWORD 									CondFBKDisconectTime = 0;
static BYTE										CondRetryCnt[NUM_OF_COND] = {0,0};

/*************************************************************************
**		Function																													**
*************************************************************************/
void CondenserInit(void);
void ResetCondenserFaults(void);
void CondenserProcess(void);
void CondenserManage(tCondenserId id, tCapability request);
bool CondenserGetRunStatus(tCondenserId id);
bool CondenserGetAlarms(tCondAlarms Id);
void CondenserTimeManagement(void);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void UpdateCondenser(void);
static void CondenserCircuitBreakerFaults(void);
static void CondenserThermostatFaults(void);
static void CondenserLoadParameters (void); 
/*************************************************************************
* Function Name	:	CondenserInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CondenserInit(void)
{
	BYTE CondIndx;
    
	for(CondIndx = COND1; CondIndx < NUM_OF_COND; CondIndx++)
	{
		Condenser[CondIndx].NewState			= DISABLE;
		Condenser[CondIndx].Command.Output = DISABLE;
		
		ClearFaultCounters(&Condenser[CondIndx].ConnectorFBK.Fault);
		ClearFaultCounters(&Condenser[CondIndx].NoConnectorFBK.Fault);
		ClearFaultCounters(&Condenser[CondIndx].CircuitBreaker.Fault);	
		ClearPermanetFaultCounters(&Condenser[CondIndx].ConnectorFBK.PermanetFault);		
		
		ResetElementFault(&Condenser[CondIndx].ConnectorFBK,0);
		ResetElementFault(&Condenser[CondIndx].NoConnectorFBK,0);
		ResetElementFault(&Condenser[CondIndx].CircuitBreaker,0);
	}

	CondenserLoadParameters();
}

/*************************************************************************
* Function Name	:	ResetCondenserFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetCondenserFaults(void)
{
	BYTE CondIndx;
    
	for(CondIndx = COND1; CondIndx < NUM_OF_COND; CondIndx++)
	{		
		ClearFaultCounters(&Condenser[CondIndx].ConnectorFBK.Fault);
		ClearFaultCounters(&Condenser[CondIndx].NoConnectorFBK.Fault);

		ClearPermanetFaultCounters(&Condenser[CondIndx].ConnectorFBK.PermanetFault);		
		ClearPermanetFaultCounters(&Condenser[CondIndx].NoConnectorFBK.PermanetFault);		
		
		ResetElementFault(&Condenser[CondIndx].ConnectorFBK,0);
		ResetElementFault(&Condenser[CondIndx].NoConnectorFBK,0);
	}

}

/*************************************************************************
* Function Name	:	CondenserProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CondenserProcess(void)
{

	CondenserLoadParameters();

	Condenser[COND1].Command.Output = Condenser[COND1].NewState;
	Condenser[COND2].Command.Output = Condenser[COND2].NewState;
}

/*************************************************************************
* Function Name	:	CondenserManage
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CondenserManage(tCondenserId id,tCapability request)
{
	bool b_inhibt= false;
	static tCapability Cur = CAP_OFF;

	if(id == COND1)
	{
		if((CompressorGetCompEnable(CM1))||(CompressorGetCompEnable(CM2)))
		{
			SetTimeout(&Condenser_StopDelay[COND1],COND_DELAY_STOP_TIME);
		}

		if(EvapGetAlarms(SFM1_ANY_FLT))
		{
			b_inhibt = true;
		}

		if (request >= NUMBER_OF_CAPABLITY_LEVELS || b_inhibt)
		{
			request = CAP_OFF;
		}
		if(request == CAP_AUTO)
		{	
			if(Expired(&Condenser_StopDelay[COND1]))
			{
				Cur = CAP_OFF;
			}
			else
			{
				Cur = FULL_CAPABLITY;
			}
			request = Cur;
		}

		switch (request)
		{
			default:
			case CAP_OFF:
				Condenser[COND1].NewState = DISABLE;
			break;
			case FULL_CAPABLITY:
				Condenser[COND1].NewState = ENABLE;
				break;
		}

		if((!EvaporatorAllow_CM_AH_Run(SFM1)))
		{
			Condenser[COND1].NewState = DISABLE;
		}
	}
	else if(id == COND2)
	{
		if((CompressorGetCompEnable(CM1))||(CompressorGetCompEnable(CM2)))
		{
			SetTimeout(&Condenser_StopDelay[COND2],COND_DELAY_STOP_TIME);
		}

		if(EvapGetAlarms(SFM2_ANY_FLT))
		{
			b_inhibt = true;
		}

		if (request >= NUMBER_OF_CAPABLITY_LEVELS || b_inhibt)
		{
			request = CAP_OFF;
		}
		if(request == CAP_AUTO)
		{		
			if(Expired(&Condenser_StopDelay[COND2]))
			{
				Cur = CAP_OFF;
			}
			else
			{
				Cur = FULL_CAPABLITY;
			}
		
//			if((GetDefrostUnitStartRun(UNIT1))&&(GetDefrostUnitEnableStartUp(UNIT1))&&(GetDefrostDefrost_EfmCfm_ReStart(UNIT1)))
//			{
//				Cur = CAP_OFF;
//			}
			request = Cur;
		}

		switch (request)
		{
			default:
			case CAP_OFF:
				Condenser[COND2].NewState = DISABLE;
			break;
			case FULL_CAPABLITY:
				Condenser[COND2].NewState = ENABLE;
				break;
		}

		if((!EvaporatorAllow_CM_AH_Run(SFM2)))
		{
			Condenser[COND2].NewState = DISABLE;
		}
	}
}


/*************************************************************************
* Function Name	:	CondenserGetRunStatus
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CondenserGetRunStatus(tCondenserId id)
{
	if(id == COND1)
	{
		if(GetDigitalInput(DI_UNIT1_CFM1_FBK))
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	else if(id == COND2)
	{
		if(GetDigitalInput(DI_UNIT1_CFM2_FBK))
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	
	else
	{
		return false;
	}
}
/*************************************************************************
* Function Name	:	CondenserGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool CondenserGetAlarms(tCondAlarms Id)
{
	switch(Id)
	{
		default:
		case COND1_CBK:
			return (Condenser[COND1].CircuitBreaker.Fault.Event?(true):(false));
		case COND1_FBK_L:
			return (Condenser[COND1].ConnectorFBK.Fault.Event?(true):(false));
		case COND1_FBK_H:
			return (Condenser[COND1].NoConnectorFBK.Fault.Event?(true):(false));
		case COND1_FB_SUC_LOCK:
			return (Condenser[COND1].ConnectorFBK.PermanetFault.Event?(true):(false));
		case COND1_OT:
			return (Condenser[COND1].Thermostat.Fault.Event?(true):(false));
		case COND1_ANY_FLT:
			return ((Condenser[COND1].CircuitBreaker.Fault.Event
				     ||Condenser[COND1].ConnectorFBK.PermanetFault.Event)?(true):(false));
		case COND2_CBK:
			return (Condenser[COND2].CircuitBreaker.Fault.Event?(true):(false));
		case COND2_FBK_L:
			return (Condenser[COND2].ConnectorFBK.Fault.Event?(true):(false));
		case COND2_FBK_H:
			return (Condenser[COND2].NoConnectorFBK.Fault.Event?(true):(false));
		case COND2_FB_SUC_LOCK:
			return (Condenser[COND2].ConnectorFBK.PermanetFault.Event?(true):(false));
		case COND2_OT:
			return (Condenser[COND2].Thermostat.Fault.Event?(true):(false));
		case COND2_ANY_FLT:
			return ((Condenser[COND2].CircuitBreaker.Fault.Event
				    ||Condenser[COND2].ConnectorFBK.PermanetFault.Event)?(true):(false));
	}
}

/*************************************************************************
* Function Name	:	CondenserTimeManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CondenserTimeManagement(void)
{
	UpdateCondenser();

	if(FaultReset()!=DISABLE)
	{
		ResetCondenserFaults();
	}
	else
	{
		CondenserCircuitBreakerFaults();
		CondenserThermostatFaults();
		FBKFaultDetect(DISABLE,ENABLE,Condenser[COND1].Command.Output,Condenser[COND1].RealDO,&Condenser[COND1].ConnectorFBK,&Condenser[COND1].NoConnectorFBK, CondFBKFaultTime);
		FBKFaultDetect(DISABLE,ENABLE,Condenser[COND2].Command.Output,Condenser[COND2].RealDO,&Condenser[COND2].ConnectorFBK,&Condenser[COND2].NoConnectorFBK, CondFBKFaultTime);
		SetElementPermanentFault(&Condenser[COND1].ConnectorFBK,CondFBKRetryCount,CondFBKRetryTime,0);
		SetElementPermanentFault(&Condenser[COND2].ConnectorFBK,CondFBKRetryCount,CondFBKRetryTime,0);
			
		UpdateTimer(&Condenser[COND1].ConnectorFBK.PermanetFault.Timer);
		UpdateTimer(&Condenser[COND2].ConnectorFBK.PermanetFault.Timer);		
	}	
}

void UpdateCondenser(void)
{
	Condenser[COND1].ConnectorFBK.Input 	= ((GetDigitalInput(DI_UNIT1_CFM1_FBK)== true)?(ENABLE):(DISABLE));
	Condenser[COND1].CircuitBreaker.Input = ((GetDigitalInput(DI_UNIT1_CFM1_CB)== true)?(ENABLE):(DISABLE));
	Condenser[COND2].ConnectorFBK.Input 	= ((GetDigitalInput(DI_UNIT1_CFM2_FBK)== true)?(ENABLE):(DISABLE));
	Condenser[COND2].CircuitBreaker.Input = ((GetDigitalInput(DI_UNIT1_CFM2_CB)== true)?(ENABLE):(DISABLE));
	Condenser[COND1].Thermostat.Input 	= ENABLE;//((GetDigitalInput(DI_UNIT1_CFM1_OT)== true)?(ENABLE):(DISABLE));
	Condenser[COND2].Thermostat.Input 	= ENABLE;//((GetDigitalInput(DI_UNIT1_CFM2_OT)== true)?(ENABLE):(DISABLE));
	
	if(Condenser[COND1].ConnectorFBK.Fault.Event && !Condenser[COND1].ConnectorFBK.PermanetFault.Event)
	{
		CondRetryCnt[COND1]++;
		
		if(CondRetryCnt[COND1]<CondFBKDisconectTime)
		{
			SetDigitalOutput(DO_UNIT1_CFM1, false);
		}
		else
		{
			ResetElementFault(&Condenser[COND1].ConnectorFBK,0);	
			CondRetryCnt[COND1] = 0;
		}
	}
	else
	{	
		SetDigitalOutput(DO_UNIT1_CFM1, Condenser[COND1].Command.Output);
	}

	if(Condenser[COND2].ConnectorFBK.Fault.Event && !Condenser[COND2].ConnectorFBK.PermanetFault.Event)
	{
		CondRetryCnt[COND2]++;
		
		if(CondRetryCnt[COND2]<10)
		{
			SetDigitalOutput(DO_UNIT1_CFM2, false);
		}
		else
		{
			ResetElementFault(&Condenser[COND2].ConnectorFBK,0);	
			CondRetryCnt[COND2] = 0;
		}
	}
	else
	{	
		SetDigitalOutput(DO_UNIT1_CFM2, Condenser[COND2].Command.Output);
	}
				
	Condenser[COND1].RealDO = ((GetDigitalOutput(DO_UNIT1_CFM1)== true)? ENABLE:DISABLE);	
	Condenser[COND2].RealDO = ((GetDigitalOutput(DO_UNIT1_CFM2)== true)? ENABLE:DISABLE);	
}


/*************************************************************************
* Function Name	:	CondenserCircuitBreakerFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CondenserThermostatFaults(void)
{ 
	BYTE CondIndx;
	
	for(CondIndx=0;CondIndx < NUM_OF_COND;CondIndx++)
	{
		if(Condenser[CondIndx].Thermostat.Input == DISABLE)
		{
			SetElementFault(&Condenser[CondIndx].Thermostat,CondOTFaultTime);
		}
		else
		{
			ResetElementFault(&Condenser[CondIndx].Thermostat,5);
		}
	}
}

/*************************************************************************
* Function Name	:	CondenserCircuitBreakerFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void CondenserCircuitBreakerFaults(void)
{ 
	BYTE CondIndx;
	
	for(CondIndx=0;CondIndx < NUM_OF_COND;CondIndx++)
	{
		if(Condenser[CondIndx].CircuitBreaker.Input == DISABLE)
		{
			SetElementFault(&Condenser[CondIndx].CircuitBreaker,CondCBFaultTime);
		}
		else
		{
			ResetElementFault(&Condenser[CondIndx].CircuitBreaker,5);
		}
	}
}
/*************************************************************************
* Function Name	:	CondenserLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void CondenserLoadParameters(void)
{
	static bool ParmInited = false;

	if(ParamIsParamValueChange()||!ParmInited)
	{
		ParmInited = true;
		CondCBFaultTime = 10;
#if NDEBUG
		CondFBKFaultTime = ParamGet(PRM_FEEDBACK_ALARM_ACK_TIME_MS)/1000.0f; //10 
#else	
		CondFBKFaultTime = 4.0f;
#endif
		CondFBKRetryCount = 6;
		CondFBKRetryTime = 10;
		CondOTFaultTime  = 30;
		CondFBKDisconectTime = 5;

	}
}
