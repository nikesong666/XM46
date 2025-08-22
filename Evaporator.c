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
static SetTimerTypeDef		EmrDelay[NUMBER_OF_SFM];
static SetTimerTypeDef		NormDelay[NUMBER_OF_SFM];
static SetTimerTypeDef		EFM_StartUpTime[NUMBER_OF_SFM];
static SetTimerTypeDef		EFM_EndUpTime[NUMBER_OF_SFM];
static EvaporatorTypeDef	Evaporator[NUMBER_OF_SFM];
static tEvapSpeed 			Cmd_Req[NUMBER_OF_SFM];
static BYTE  				EvapRetryCnt[NUMBER_OF_SFM][NUMBER_OF_SPEED] = {0};
static DWORD				EvapFBKFaultTime = 0;
static DWORD				EvapCBFaultTime = 0; 
static DWORD				EvapOTFaultTime = 0; 
static DWORD				EvapFBKRetryCount = 0;
static DWORD				EvapFBKRetryTime = 0;
static DWORD				EvapFBKDisconectTime = 0;
//static WORD              	EvapSimFreq[NUMBER_OF_SFM];
//static WORD               EvapFreq[NUMBER_OF_SFM];
//static WORD               EvapCmd[NUMBER_OF_SFM];
static bool 				EFM_StartUp[NUMBER_OF_SFM] = {false,false};
static bool 				Pre_EFM_StartUp[NUMBER_OF_SFM] = {false,false};
static bool					HighPermit[NUMBER_OF_SFM] = {true,true}; 
//static bool				EvapSimEn[NUMBER_OF_SFM];

//======================================================================
static InvTypeDef          EmgInv;

/*************************************************************************
**		Function																													**
*************************************************************************/
void EvaporatorInit (void);
void ResetEvaporatorFaults(void);
void EvaporatorProcess (void);
void SetEvapSpeedRequest (tSFMId id,tEvapSpeed request);
bool EvapGetAlarms(tEvapAlarmsID id);
void EvaporatorTimeManagement(void);
bool EvaporatorAllow_CM_AH_Run(tSFMId id);

/*************************************************************************
**		Intelnal Function																									**
*************************************************************************/
static void UpdateEvaporator(void);
static void EvaporatorLoadParameters (void);
static void EvaporatorCmdUpdate(tSFMId id);
static void EvaporatorCircuitBreakerFaults(void);
static void EvaporatorThermostatFaults(void);

/*************************************************************************
* Function Name	:	EvaporatorInit
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void EvaporatorInit (void)
{
	BYTE EvapIndx,FbkIndx;

	EvaporatorLoadParameters();
	
	for(EvapIndx=0; EvapIndx < NUMBER_OF_SFM; EvapIndx++)
	{
		// Reset Counters
		for(FbkIndx=0;FbkIndx< NUMBER_OF_SPEED;FbkIndx++)
		{
			Evaporator[EvapIndx].NewState[FbkIndx] = DISABLE;
			Evaporator[EvapIndx].Command[FbkIndx].Output = DISABLE;
			ClearFaultCounters(&Evaporator[EvapIndx].ConnectorFBK[FbkIndx].Fault);
			ClearFaultCounters(&Evaporator[EvapIndx].NoConnectorFBK[FbkIndx].Fault);
			ClearPermanetFaultCounters(&Evaporator[EvapIndx].ConnectorFBK[FbkIndx].PermanetFault);
		}
		ClearFaultCounters(&Evaporator[EvapIndx].CircuitBreaker.Fault);
		SetTimeout(&EFM_StartUpTime[EvapIndx],0);
		SetTimeout(&EFM_EndUpTime[EvapIndx],0);
	}
		
	SetTimeout(&EmrDelay[SFM1],  0);
	SetTimeout(&NormDelay[SFM1], 0);	
	SetTimeout(&EmrDelay[SFM2],  0);
	SetTimeout(&NormDelay[SFM2], 0);	
}
/*************************************************************************
* Function Name	:	ResetEvaporatorFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void ResetEvaporatorFaults (void)
{
	BYTE EvapIndx,FbkIndx;

	for(EvapIndx=0;EvapIndx < NUMBER_OF_SFM; EvapIndx++)
	{
		for(FbkIndx=0;FbkIndx< NUMBER_OF_SPEED;FbkIndx++)
		{
			ClearFaultCounters(&Evaporator[EvapIndx].ConnectorFBK[FbkIndx].Fault);
			ClearFaultCounters(&Evaporator[EvapIndx].NoConnectorFBK[FbkIndx].Fault);
			
			ClearPermanetFaultCounters(&Evaporator[EvapIndx].ConnectorFBK[FbkIndx].PermanetFault);
			ClearPermanetFaultCounters(&Evaporator[EvapIndx].NoConnectorFBK[FbkIndx].PermanetFault);
			
			ResetElementFault(&Evaporator[EvapIndx].ConnectorFBK[FbkIndx],0);
			ResetElementFault(&Evaporator[EvapIndx].NoConnectorFBK[FbkIndx],0);
		}		
	}

}

/*************************************************************************
* Function Name	:	EvaporatorProcess
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void EvaporatorProcess(void)
{
	EvaporatorLoadParameters();

	switch (Cmd_Req[SFM1])
	{
	case EFM_STOP:
	default:
		Evaporator[SFM1].Command[NORM].Output = DISABLE;
		Evaporator[SFM1].Command[EMER].Output = DISABLE;
		break;

	case EFM_EMER:
		SetTimeout(&EmrDelay[SFM1],2000);
		if(Expired(&NormDelay[SFM1]))
		{
			Evaporator[SFM1].Command[NORM].Output = DISABLE;
			Evaporator[SFM1].Command[EMER].Output = ENABLE;
		}
		else
		{
			Evaporator[SFM1].Command[NORM].Output = DISABLE;
			Evaporator[SFM1].Command[EMER].Output = DISABLE;
		}
		break;

	case EFM_NORMAL:
		SetTimeout(&NormDelay[SFM1],2000);
		if(Expired(&EmrDelay[SFM1]))
		{
			Evaporator[SFM1].Command[NORM].Output = ENABLE;
			Evaporator[SFM1].Command[EMER].Output = DISABLE;
		}
		else
		{
			Evaporator[SFM1].Command[NORM].Output = DISABLE;
			Evaporator[SFM1].Command[EMER].Output = DISABLE;
		}
		break;
	}  

	switch (Cmd_Req[SFM2])
	{
	case EFM_STOP:
	default:
		Evaporator[SFM2].Command[NORM].Output = DISABLE;
		Evaporator[SFM2].Command[EMER].Output = DISABLE;
		break;

	case EFM_EMER:
		SetTimeout(&EmrDelay[SFM2],2000);
		if(Expired(&NormDelay[SFM2]))
		{
			Evaporator[SFM2].Command[NORM].Output = DISABLE;
			Evaporator[SFM2].Command[EMER].Output = ENABLE;
		}
		else
		{
			Evaporator[SFM2].Command[NORM].Output = DISABLE;
			Evaporator[SFM2].Command[EMER].Output = DISABLE;
		}
		break;

	case EFM_NORMAL:
		SetTimeout(&NormDelay[SFM2],2000);
		if(Expired(&EmrDelay[SFM2]))
		{
			Evaporator[SFM2].Command[NORM].Output = ENABLE;
			Evaporator[SFM2].Command[EMER].Output = DISABLE;
		}
		else
		{
			Evaporator[SFM2].Command[NORM].Output = DISABLE;
			Evaporator[SFM2].Command[EMER].Output = DISABLE;
		}
		break;
	}  
}

/*************************************************************************
* Function Name	:	SetEvapSpeedRequest
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void SetEvapSpeedRequest(tSFMId id,tEvapSpeed request)
{
	EvaporatorCmdUpdate(id);
	
	if (request >= NUMBER_OF_EFM_SPEED) 
	{
		request = EFM_STOP;
	}

	if(request == EFM_STOP )
	{
		Cmd_Req[id] = EFM_STOP;
	}
	else 
	{
		if(EFM_EMER == request)
		{
			Cmd_Req[id] = EFM_EMER;
		}
		else if(EFM_NORMAL == request)
		{

			Cmd_Req[id] = EFM_NORMAL;
		}
	}
	
	if(Cmd_Req[id] == EFM_EMER)
	{
		Evaporator[id].NewState[NORM] = DISABLE; 
		Evaporator[id].NewState[EMER] = ENABLE; 
	}
	else if(Cmd_Req[id] == EFM_NORMAL)
	{
		Evaporator[id].NewState[NORM] = ENABLE; 
		Evaporator[id].NewState[EMER] = DISABLE; 
	}	
	else
	{
		Evaporator[id].NewState[NORM] = DISABLE; 
		Evaporator[id].NewState[EMER] = DISABLE; 
	}	
}

/*************************************************************************
* Function Name	:	EvapGetAlarms
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool EvapGetAlarms(tEvapAlarmsID id)
{
	switch (id)
	{
		case SFM1_CB:
			return (Evaporator[SFM1].CircuitBreaker.Fault.Event?(true):(false));	
		case SFM2_CB:
			return (Evaporator[SFM2].CircuitBreaker.Fault.Event?(true):(false));	
		case SFM1_OT:
			return (Evaporator[SFM1].Thermostat.Fault.Event?(true):(false));	
		case SFM2_OT:
			return (Evaporator[SFM2].Thermostat.Fault.Event?(true):(false));				
		case SFM1_FBK_NORM:
			return (Evaporator[SFM1].ConnectorFBK[NORM].Fault.Event?(true):(false));
		case SFM1_FBK_EMG:
			return (Evaporator[SFM1].ConnectorFBK[EMER].Fault.Event?(true):(false));	
		case SFM2_FBK_NORM:
			return (Evaporator[SFM2].ConnectorFBK[NORM].Fault.Event?(true):(false));
		case SFM2_FBK_EMG:
			return (Evaporator[SFM2].ConnectorFBK[EMER].Fault.Event?(true):(false));	
		case SFM1_NMOR_FBK_LOCK:
			return (Evaporator[SFM1].ConnectorFBK[NORM].PermanetFault.Event?(true):(false));
		case SFM1_EMG_FBK_LOCK:
			return (Evaporator[SFM1].ConnectorFBK[EMER].PermanetFault.Event?(true):(false));
		case SFM2_NMOR_FBK_LOCK:
			return (Evaporator[SFM2].ConnectorFBK[NORM].PermanetFault.Event?(true):(false));
		case SFM2_EMG_FBK_LOCK:
			return (Evaporator[SFM2].ConnectorFBK[EMER].PermanetFault.Event?(true):(false));
		
		case SFM1_ANY_FLT:
			return ((Evaporator[SFM1].CircuitBreaker.Fault.Event||Evaporator[SFM1].ConnectorFBK[NORM].Fault.Event||Evaporator[SFM1].ConnectorFBK[NORM].PermanetFault.Event)?(true):(false));
		case SFM2_ANY_FLT:
			return ((Evaporator[SFM2].CircuitBreaker.Fault.Event||Evaporator[SFM2].ConnectorFBK[NORM].Fault.Event||Evaporator[SFM2].ConnectorFBK[NORM].PermanetFault.Event)?(true):(false));
		default:
			return false;
	}
}

/*************************************************************************
* Function Name	:	EvaporatorTimeManagement
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
void EvaporatorTimeManagement(void)
{	
	FunctionalState Inb;
	
	UpdateEvaporator();	
		
	if(FaultReset()!=DISABLE)
	{
		ResetEvaporatorFaults();
	}
	else
	{
		EvaporatorCircuitBreakerFaults();
		EvaporatorThermostatFaults();
		
		if(Evaporator[SFM1].CircuitBreaker.Input || Evaporator[SFM1].Thermostat.Input)
		{
			Inb = DISABLE;
		}
		else
		{
			Inb = ENABLE;
		}
		FBKFaultDetect(Inb, ENABLE, Evaporator[SFM1].Command[NORM].Output, Evaporator[SFM1].RealDO[NORM], &Evaporator[SFM1].ConnectorFBK[NORM], &Evaporator[SFM1].NoConnectorFBK[NORM], EvapFBKFaultTime);
		FBKFaultDetect(DISABLE, ENABLE, Evaporator[SFM1].Command[EMER].Output, Evaporator[SFM1].RealDO[EMER], &Evaporator[SFM1].ConnectorFBK[EMER], &Evaporator[SFM1].NoConnectorFBK[EMER], EvapFBKFaultTime);
	
		if(Evaporator[SFM2].CircuitBreaker.Input|| Evaporator[SFM2].Thermostat.Input)
		{
			Inb = DISABLE;
		}
		else
		{
			Inb = ENABLE;
		}

		FBKFaultDetect(Inb, ENABLE, Evaporator[SFM2].Command[NORM].Output, Evaporator[SFM2].RealDO[NORM], &Evaporator[SFM2].ConnectorFBK[NORM], &Evaporator[SFM2].NoConnectorFBK[NORM], EvapFBKFaultTime);
		FBKFaultDetect(DISABLE, ENABLE, Evaporator[SFM2].Command[EMER].Output, Evaporator[SFM2].RealDO[EMER], &Evaporator[SFM2].ConnectorFBK[EMER], &Evaporator[SFM2].NoConnectorFBK[EMER], EvapFBKFaultTime);
	
		
		SetElementPermanentFault(&Evaporator[SFM1].ConnectorFBK[NORM],EvapFBKRetryCount,EvapFBKRetryTime,0);
		SetElementPermanentFault(&Evaporator[SFM1].ConnectorFBK[EMER],EvapFBKRetryCount,EvapFBKRetryTime,0);
		SetElementPermanentFault(&Evaporator[SFM2].ConnectorFBK[NORM],EvapFBKRetryCount,EvapFBKRetryTime,0);
		SetElementPermanentFault(&Evaporator[SFM2].ConnectorFBK[EMER],EvapFBKRetryCount,EvapFBKRetryTime,0);
	
		UpdateTimer(&Evaporator[SFM1].ConnectorFBK[NORM].PermanetFault.Timer);
		UpdateTimer(&Evaporator[SFM1].ConnectorFBK[EMER].PermanetFault.Timer);
		UpdateTimer(&Evaporator[SFM2].ConnectorFBK[NORM].PermanetFault.Timer);
		UpdateTimer(&Evaporator[SFM2].ConnectorFBK[EMER].PermanetFault.Timer);		
	}
	
}

/*************************************************************************
* Function Name	:	EvaporatorAllow_CM_AH_Run
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
bool EvaporatorAllow_CM_AH_Run(tSFMId id)
{
	static bool	Result[NUMBER_OF_SFM] = {false,false};
	
	if(MODE_SELFTEST == ModesGetMode())
	{
		return false;
	}
	else
	{
		if(id == SFM1)
		{
			EFM_StartUp[id] = GetDigitalInput(DI_UNIT1_EFM1_FBK) && GetDigitalOutput(DO_UNIT1_EFM1)&& (!GetDigitalOutput(DO_UNIT1_EFM1_EMER));
		}
		else if(id == SFM2)
		{
			EFM_StartUp[id] = GetDigitalInput(DI_UNIT1_EFM2_FBK) && GetDigitalOutput(DO_UNIT1_EFM2)&& (!GetDigitalOutput(DO_UNIT1_EFM2_EMER));
		}
		
		if((true == EFM_StartUp[id])&&(false == Pre_EFM_StartUp[id]))
		{
			SetTimeout(&EFM_StartUpTime[id], 5000);
		}
		if((false == EFM_StartUp[id])&&(true == Pre_EFM_StartUp[id]))
		{
			SetTimeout(&EFM_EndUpTime[id], 10000);
		}
		
		Pre_EFM_StartUp[id] = EFM_StartUp[id];

		if((EFM_StartUp[id] == true)&&(Expired(&EFM_StartUpTime[id])))
		{
			Result[id] = true;
		}
		else if((EFM_StartUp[id] == false)&&(Expired(&EFM_EndUpTime[id])))
		{
			Result[id] = false;
		}
		
		return Result[id];
	}
}


/*************************************************************************
* Function Name	:	UpdateEvaporator
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void UpdateEvaporator(void)
{
	static bool Cmd[2][2] = {false};
	Evaporator[SFM1].CircuitBreaker.Input 	  = ((GetDigitalInput(DI_UNIT1_EFM1_CB)== true)?(ENABLE):(DISABLE));
	Evaporator[SFM1].Thermostat.Input 		    = ENABLE;//((GetDigitalInput(DI_UNIT1_EFM1_OT)== true)?(ENABLE):(DISABLE));
	Evaporator[SFM1].ConnectorFBK[NORM].Input = ((GetDigitalInput(DI_UNIT1_EFM1_FBK)== true)?(ENABLE):(DISABLE));
	Evaporator[SFM1].ConnectorFBK[EMER].Input = ((GetDigitalInput(DI_UNIT1_EFM1_EMG_FBK)== true)?(ENABLE):(DISABLE));  
	
	Evaporator[SFM2].CircuitBreaker.Input 	  = ((GetDigitalInput(DI_UNIT1_EFM2_CB)== true)?(ENABLE):(DISABLE));
	Evaporator[SFM2].Thermostat.Input 		    = ENABLE;//((GetDigitalInput(DI_UNIT1_EFM2_OT)== true)?(ENABLE):(DISABLE));
	Evaporator[SFM2].ConnectorFBK[NORM].Input = ((GetDigitalInput(DI_UNIT1_EFM2_FBK)== true)?(ENABLE):(DISABLE));
	Evaporator[SFM2].ConnectorFBK[EMER].Input = ((GetDigitalInput(DI_UNIT1_EFM2_EMG_FBK)== true)?(ENABLE):(DISABLE));

		
	if((MODE_EMER_VENT != ModesGetMode()) && (MODE_SELFTEST != ModesGetMode()))
	{
		Cmd[SFM1][EMER] = Evaporator[SFM1].Command[EMER].Output;
		Cmd[SFM2][EMER] = Evaporator[SFM2].Command[EMER].Output;
		//****SFM1 NORMAL****//
		if(Evaporator[SFM1].ConnectorFBK[NORM].Fault.Event && !Evaporator[SFM1].ConnectorFBK[NORM].PermanetFault.Event)
		{
			EvapRetryCnt[SFM1][NORM]++;
			
			if(EvapRetryCnt[SFM1][NORM]<EvapFBKDisconectTime)
			{
				Cmd[SFM1][NORM] = false;
			}
			else
			{
				ResetElementFault(&Evaporator[SFM1].ConnectorFBK[NORM],0);	
				EvapRetryCnt[SFM1][NORM] = 0;
			}
		}
		else
		{	
			Cmd[SFM1][NORM] = Evaporator[SFM1].Command[NORM].Output;
		}

		//****SFM2 NORMAL****//
		if(Evaporator[SFM2].ConnectorFBK[NORM].Fault.Event && !Evaporator[SFM2].ConnectorFBK[NORM].PermanetFault.Event)
		{
			EvapRetryCnt[SFM2][NORM]++;
			
			if(EvapRetryCnt[SFM2][NORM]<EvapFBKDisconectTime)
			{
				Cmd[SFM2][NORM] = false;
			}
			else
			{
				ResetElementFault(&Evaporator[SFM2].ConnectorFBK[NORM],0);	
				EvapRetryCnt[SFM2][NORM] = 0;
			}
		}
		else
		{	
			Cmd[SFM2][NORM] = Evaporator[SFM2].Command[NORM].Output;;
		}
	}
	else
	{
		Cmd[SFM1][NORM] = Evaporator[SFM1].Command[NORM].Output;
		Cmd[SFM2][NORM] = Evaporator[SFM2].Command[NORM].Output;
		//****SFM1 EMER****//
		if(Evaporator[SFM1].ConnectorFBK[EMER].Fault.Event && !Evaporator[SFM1].ConnectorFBK[EMER].PermanetFault.Event)
		{
			EvapRetryCnt[SFM1][EMER]++;
			
			if(EvapRetryCnt[SFM1][EMER]<10)
			{
				Cmd[SFM1][EMER] = false;
			}
			else
			{
				ResetElementFault(&Evaporator[SFM1].ConnectorFBK[EMER],0);	
				EvapRetryCnt[SFM1][EMER] = 0;
			}
		}
		else
		{	
			Cmd[SFM1][EMER] = Evaporator[SFM1].Command[EMER].Output;		
		}	
		//****SFM2 EMER****//	
		if(Evaporator[SFM2].ConnectorFBK[EMER].Fault.Event && !Evaporator[SFM2].ConnectorFBK[EMER].PermanetFault.Event)
		{
			EvapRetryCnt[SFM2][EMER]++;
			
			if(EvapRetryCnt[SFM2][EMER]<10)
			{
				Cmd[SFM2][EMER] = false;
			}
			else
			{
				ResetElementFault(&Evaporator[SFM2].ConnectorFBK[EMER],0);	
				EvapRetryCnt[SFM2][EMER] = 0;
			}
		}
		else
		{	
			Cmd[SFM2][EMER] = Evaporator[SFM2].Command[EMER].Output;		
		}
	}
	
	SetDigitalOutput(DO_UNIT1_EFM1,  	   Cmd[SFM1][NORM]);
	SetDigitalOutput(DO_UNIT1_EFM1_EMER, Cmd[SFM1][EMER]);
	SetDigitalOutput(DO_UNIT1_EFM2,   	 Cmd[SFM2][NORM]);
	SetDigitalOutput(DO_UNIT1_EFM2_EMER, Cmd[SFM2][EMER]);
	
	Evaporator[SFM1].RealDO[NORM] = ((GetDigitalOutput(DO_UNIT1_EFM1)== true)? (ENABLE):(DISABLE));
	Evaporator[SFM1].RealDO[EMER] = ((GetDigitalOutput(DO_UNIT1_EFM1_EMER)== true)? (ENABLE):(DISABLE));
	Evaporator[SFM2].RealDO[NORM] = ((GetDigitalOutput(DO_UNIT1_EFM2)== true)? (ENABLE):(DISABLE));
	Evaporator[SFM2].RealDO[EMER] = ((GetDigitalOutput(DO_UNIT1_EFM2_EMER)== true)? (ENABLE):(DISABLE));
		
}
/*************************************************************************
* Function Name	:	EvaporatorLoadParameters
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void EvaporatorLoadParameters(void)
{
	static bool ParmInited = false;

	if(ParamIsParamValueChange()||!ParmInited)
	{
		ParmInited = true;
	
		EvapFBKFaultTime = 4.0f;    
		EvapCBFaultTime = 10; 
		EvapOTFaultTime = 30;
		EvapFBKRetryCount = 6;
		EvapFBKRetryTime = 10;
		EvapFBKDisconectTime = 5;
	}	
}

/*************************************************************************
* Function Name	:	EvaporatorCmdUpdate
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void EvaporatorCmdUpdate(tSFMId id)
{
	if((id == SFM1)||(id == SFM2))
	{
		if(false)//(GetDefrostUnitStartRun(UNIT1))&&(GetDefrostUnitEnableStartUp(UNIT1))&&(GetDefrostDefrost_EfmCfm_ReStart(UNIT1)))
		{
			HighPermit[id] = false;
		}
		else
		{
			HighPermit[id] = true;
		}		
	}
	else
	{
		HighPermit[id] = true;
	}
}

/*************************************************************************
* Function Name	:	EvaporatorCircuitBreakerFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void EvaporatorCircuitBreakerFaults(void)
{
	BYTE EvapIndx;
	
	for(EvapIndx=0; EvapIndx< NUMBER_OF_SFM; EvapIndx++)
	{
		if(Evaporator[EvapIndx].CircuitBreaker.Input == DISABLE )
		{
			SetElementFault(&Evaporator[EvapIndx].CircuitBreaker,EvapCBFaultTime);
		}
		else
		{
			ResetElementFault(&Evaporator[EvapIndx].CircuitBreaker,5);
		}
	}
}

/*************************************************************************
* Function Name	:	EvaporatorThormostorFaults
* Description	:	
* Input			:	
* Output		:	
* Return		:	
**************************************************************************/
static void EvaporatorThermostatFaults(void)
{
	BYTE EvapIndx;
	
	for(EvapIndx=0; EvapIndx< NUMBER_OF_SFM; EvapIndx++)
	{
		if(Evaporator[EvapIndx].Thermostat.Input == DISABLE )
		{
			SetElementFault(&Evaporator[EvapIndx].Thermostat,EvapOTFaultTime);
		}
		else
		{
			ResetElementFault(&Evaporator[EvapIndx].Thermostat,5);
		}
	}
}
//}
/***************************************************************************/
/** @} <--  End of file  -->                                               */
/***************************************************************************/
